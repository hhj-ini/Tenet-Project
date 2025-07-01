#include "MatchingManager.h"
#include "Protocol.h"


MatchingManager::MatchingManager()
	: ServerManager(7000, 8000)
{
}

void MatchingManager::ProcessMatcing()
{
	int PortNum = ServerManager.AllocateAvailablePort();
	if (-1 == PortNum)
	{
		std::cout << PortNum << " - Haven't AvailablePort." << std::endl;
		return;
	}

	HANDLE hProcess = ServerManager.SpawnServerProcess(PortNum);
	if (!hProcess)
	{
		std::cout << "SpawnServerProcess failed - " << GetLastError() << std::endl;
	}

	for (int i = 0; i < 6; ++i)
	{
		ServerSession* Player = PlayerQueue.front();
		PlayerQueue.pop_front();	

		SC_MATCH_OK_PKT SendPkt;
		SendPkt.Init();
		SendPkt.bMatchSuccess = true;
		SendPkt.PortNumber = PortNum;
		Player->PostSend(false, SendPkt.nSize, (char*)&SendPkt);

		std::cout << "[" << i << "] Port Send / ";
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
	std::lock_guard<std::mutex> Guard(m_PlayerQueueLock);
	PlayerQueue.push_back(Session);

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


