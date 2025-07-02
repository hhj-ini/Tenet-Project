#pragma once
#include <unordered_set>
#include <unordered_map>
#include <mutex>
#include <Windows.h>

class ServerSession;

class GameServerManager {
public:
	struct GameSession {
		int GameSessionId;
		int Port;
		HANDLE ProcessHandle;
		std::vector<ServerSession*> Players;
	};

	GameServerManager(int PortMin, int PortMax);

	GameSession* LaunchServer();

private:
	int AllocateAvailablePort();	// 포트풀 관리
	int AllocateAvailableSessionId();	// 포트풀 관리
	
	HANDLE SpawnServerProcess(int Port);	// 서버 프로세스 생성
	
private:
	std::unordered_set<int> AvailablePorts;
	std::mutex PortLock;

	std::unordered_set<int> AvailableSessionId;
	std::mutex SessionIdLock;

	std::unordered_map<int, GameSession*> SessionList;

	int PortMin;
	int PortMax;
};