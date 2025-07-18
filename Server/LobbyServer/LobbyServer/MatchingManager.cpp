#include "MatchingManager.h"
#include "Protocol.h"

constexpr int MAX_GAME_PLAYER_NUM = 3;	// 원래는 6. 디버깅으로 잠시 3

MatchingManager::MatchingManager()
	: ServerManager(7000, 8000)
{
}

void MatchingManager::ProcessMatching()
{
	GameServerManager::GameSession* GS = ServerManager.LaunchServer();
	if (!GS)
	{
		std::cout << "LaunchServer Fail" << std::endl;
		return;
	}
	int PortNum = GS->Port;
	int MapNum = GS->MapNum;
	std::lock_guard<std::mutex> guard(m_PlayerQueueLock);
	if (PlayerQueue.size() != MAX_GAME_PLAYER_NUM)
	{
		std::cout << "Size of PlayerQueue is Not " << MAX_GAME_PLAYER_NUM << std::endl;
		return;
	}

	for (int i = 0; i < MAX_GAME_PLAYER_NUM; ++i)
	{
		ServerSession* Player = PlayerQueue.front();
		PlayerQueue.pop_front();	

		SC_MATCH_OK_PKT SendPkt;
		SendPkt.Init();
		SendPkt.bMatchSuccess = true;
		SendPkt.PortNumber = PortNum;
		SendPkt.MapNumber = MapNum;
		Player->PostSend(false, SendPkt.nSize, (char*)&SendPkt);
		GS->Players.push_back(Player);
		std::cout << "[" << i << "] Port Send. SessionID :" << Player->SessionID();
	}
	std::cout << std::endl;
}

void MatchingManager::RemoveSessionFromPlayerQueue(ServerSession* Session)
{
	std::lock_guard<std::mutex> Guard(m_PlayerQueueLock);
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
}

void MatchingManager::InsertSessionIntoPlayerQueue(ServerSession* Session)
{
	bool bShouldMatch = false;

	{
		std::lock_guard<std::mutex> Guard(m_PlayerQueueLock);
		PlayerQueue.push_back(Session);

		std::cout << "New Queue: ";
		for (auto& elem : PlayerQueue)
		{
			std::cout << elem->SessionID() << ", ";
		}
		std::cout << std::endl;

		if (PlayerQueue.size() >= MAX_GAME_PLAYER_NUM)
		{
			bShouldMatch = true;
		}
	}

	if (bShouldMatch)
	{
		ProcessMatching();
	}
}


