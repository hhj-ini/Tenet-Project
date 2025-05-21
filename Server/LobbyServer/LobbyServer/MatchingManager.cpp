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

void MatchingManager::InsertSessionInPlayerQueue(ServerSession* Session)
{
	m_PlayerQueueLock.lock();
	PlayerQueue.push_back(Session);
	m_PlayerQueueLock.unlock();

	if (PlayerQueue.size() >= 6)
	{
		ProcessMatcing();
	}
}


