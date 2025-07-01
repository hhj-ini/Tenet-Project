#include "MatchingManager.h"
#include "Protocol.h"


MatchingManager::MatchingManager()
{
}

void MatchingManager::ProcessMatcing()
{
	

	for (int i = 0; i < 6; ++i)
	{
		m_PlayerQueueLock.lock();
		ServerSession* Player = PlayerQueue.front();
		PlayerQueue.pop_front();
		m_PlayerQueueLock.unlock();

		SC_MATCH_OK_PKT SendPkt;
		SendPkt.Init();
		SendPkt.bMatchSuccess = true;
		SendPkt.PortNumber = 12345;
		Player->PostSend(false, SendPkt.nSize, (char*)&SendPkt);
	}
}

void MatchingManager::RemoveSessionFromPlayerQueue(ServerSession* Session)
{
	m_PlayerQueueLock.lock();	// iterator 유지하기 위해서 for 문 전체 lock. 
	for (auto i = PlayerQueue.begin(); i != PlayerQueue.end(); ++i)
	{	// O(n) 수정 필요..
		if (*i == Session) {
			PlayerQueue.erase(i);
			break;
		}
	}

	std::cout << "New Queue: ";
	for (auto& elem : PlayerQueue)
	{
		std::cout << elem->SessionID() << ", ";
	}
	std::cout << std::endl;
	m_PlayerQueueLock.unlock();
}

void MatchingManager::InsertSessionIntoPlayerQueue(ServerSession* Session)
{
	m_PlayerQueueLock.lock();
	PlayerQueue.push_back(Session);
	m_PlayerQueueLock.unlock();

	std::cout << "New Queue: ";
	for (auto& elem : PlayerQueue)
	{
		std::cout << elem->SessionID() << ", ";
	}
	std::cout << std::endl;

	if (PlayerQueue.size() >= 6)
	{
		ProcessMatcing();
	}
}


