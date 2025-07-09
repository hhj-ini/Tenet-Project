#pragma once
#include <mutex>
#include "ServerSession.h"
#include "GameServerManager.h"

class MatchingManager
{
public:
	MatchingManager();

	void ProcessMatching();

	void InsertSessionIntoPlayerQueue(ServerSession* Session);

	void RemoveSessionFromPlayerQueue(ServerSession* Session);

private:
	std::deque<ServerSession*> PlayerQueue;	// 매치 요청한 플레이어들의 세션을 저장.

	std::mutex m_PlayerQueueLock;

	GameServerManager ServerManager;
};