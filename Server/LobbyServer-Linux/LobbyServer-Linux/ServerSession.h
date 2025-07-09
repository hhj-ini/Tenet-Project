#pragma once
#pragma once
#include <unistd.h>
#include <deque>
#include <boost/asio.hpp>
#include <boost/bind/bind.hpp>
#include <array>

#include "Protocol.h"

class LobbyServer;

class ServerSession {
public:
	ServerSession(int nSessionID, boost::asio::io_context& io_context, LobbyServer* pServer);
	~ServerSession();

	int SessionID() { return m_nSessionID; }

	boost::asio::ip::tcp::socket& Socket() { return m_Socket; }

	void Init();

	void PostReceive();

	void PostSend(const bool bImmediately, const int nSize, char* pData);

private:
	void handle_write(const boost::system::error_code& error, size_t bytes_transffered);

	void handle_receive(const boost::system::error_code& error, size_t bytes_transferred);

private:
	int m_nSessionID;						// 세션 고유 id
	boost::asio::ip::tcp::socket m_Socket;	// 세션 고유 소켓

	std::array<char, MAX_RECEIVE_BUFFER_LEN> m_ReceiveBuffer;

	int m_nPacketBufferMark;
	char m_PacketBuffer[MAX_RECEIVE_BUFFER_LEN * 2];	// 먼저 받은 데이터를 저장할 용도

	std::deque<char*> m_SendDataQueue;					// 보내려는 데이터 보존용. 콜백 함수가 호출되기 이전에는 완전히 보내진 것이 아님.

	LobbyServer* m_pServer;
};