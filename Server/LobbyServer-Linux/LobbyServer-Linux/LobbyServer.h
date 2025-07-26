#pragma once
#pragma once
#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <string>
#include <thread>
#include <mutex>
#include "ServerSession.h"
#include "MatchingManager.h"
#include "Protocol.h"

class LobbyServer {
public:
	LobbyServer(boost::asio::io_context& io_context)
		: m_acceptor(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), PORT))
	{
	}

	~LobbyServer()
	{
		for (auto& session : m_SessionList)
		{
			if (session->Socket().is_open())
			{
				session->Socket().close();
			}

			delete session;
		}

		for (auto& worker : worker_threads)
		{
			worker.join();
		}
	}

	void Init(const int nMaxSessionCount)
	{
		m_ListLock.lock();
		for (int i = 0; i < nMaxSessionCount; ++i) {
			auto& io_context = static_cast<boost::asio::io_context&>(m_acceptor.get_executor().context());
			ServerSession* pSession = new ServerSession(i, io_context, this);	// 차례대로 세션 id, io_context, server 포인터
			m_SessionList.push_back(pSession);
			m_SessionQueue.insert(i);
		}
		m_ListLock.unlock();
		// 최대 동접 수 세션 리스트와 세션 큐 할당.
	}

	void Start()
	{
		std::cout << "Start Lobby Server!" << std::endl;
		PostAccept();

		int thread_num = std::thread::hardware_concurrency();
		std::cout << "core num: " << thread_num << std::endl;
		for (int i = 0; i < thread_num; ++i)
		{
			worker_threads.emplace_back([this, i]() {
				auto& io_context = static_cast<boost::asio::io_context&>(m_acceptor.get_executor().context());
				io_context.run();
				});
		}
	}

	void CloseSession(const int nSessionID)
	{
		std::cout << "CloseSession - thread num : " << std::this_thread::get_id() << std::endl;
		std::cout << "Client [" << nSessionID << "] end Connection." << std::endl;
		MatchMaker.RemoveSessionFromPlayerQueue(m_SessionList[nSessionID]);
		m_SessionList[nSessionID]->Socket().close();

		m_ListLock.lock();
		m_SessionQueue.insert(nSessionID);	// 다시 사용 가능하도록 세션 id 를 push
		m_ListLock.unlock();

		if (!m_bIsAccepting)
		{
			PostAccept();
		}
	}

	void ProcessPacket(const int nSessionID, const char* pData)
	{
		std::cout << "ProcessPacket - thread num : " << std::this_thread::get_id() << std::endl;
		PKT_HEADER* pHeader = (PKT_HEADER*)pData;

		switch (pHeader->nID) {
		case LOGIN_PKT_CS:	// 로그인 요청
		{
			CS_LOGIN_PKT* pPacket = (CS_LOGIN_PKT*)pData;

			std::cout << "Client Login" << std::endl;

			SC_LOGIN_OK_PKT SendPkt;
			SendPkt.Init();
			SendPkt.bConnectSuccess = true;

			m_SessionList[nSessionID]->PostSend(false, SendPkt.nSize, (char*)&SendPkt);
			break;
		}
		case MATCH_REQUEST_CS:	// 매칭 요청
		{
			std::cout << "Client[" << nSessionID << "] Request Matching." << std::endl;

			MatchMaker.InsertSessionIntoPlayerQueue(m_SessionList[nSessionID]);

			break;
		}
		case MATCH_CANCEL_CS:	// 매칭 요청 취소
		{
			std::cout << "Client[" << nSessionID << "] Cancel Matching." << std::endl;

			MatchMaker.RemoveSessionFromPlayerQueue(m_SessionList[nSessionID]);
			break;
		}
		}
		return;
	}

private:
	bool PostAccept()
	{
		std::cout << "PostAccept - thread num : " << std::this_thread::get_id() << std::endl;
		if (m_SessionQueue.empty())
		{
			m_bIsAccepting = false;
			return false;
		}

		m_bIsAccepting = true;

		m_ListLock.lock();
		int SessionID = *m_SessionQueue.begin();
		m_SessionQueue.erase(SessionID);
		m_ListLock.unlock();

		m_acceptor.async_accept(
			m_SessionList[SessionID]->Socket(),
			boost::bind(&LobbyServer::handle_accept,
				this,
				m_SessionList[SessionID],
				boost::asio::placeholders::error)
		);

		return true;
	}

	void handle_accept(ServerSession* pSession, const boost::system::error_code& error)
	{
		std::cout << "handle_accept - thread num : " << std::this_thread::get_id() << std::endl;
		if (!error)
		{
			std::cout << "Client Connect Success. Session ID : " << pSession->SessionID() << std::endl;

			pSession->Init();
			pSession->PostReceive();

			PostAccept();	// 다음 클라이언트의 연결을 accept 하기 위함. 
		}
		else
		{
			std::cout << "error No: " << error.value() << ", error Message : " << error.message() << std::endl;
		}
	}


private:
	// int m_nSeqNumber;

	bool m_bIsAccepting;

	boost::asio::ip::tcp::acceptor m_acceptor;

	std::vector<ServerSession*> m_SessionList;
	std::unordered_set<int> m_SessionQueue;

	std::mutex m_ListLock;
	std::vector<std::thread> worker_threads;

	MatchingManager MatchMaker;
};