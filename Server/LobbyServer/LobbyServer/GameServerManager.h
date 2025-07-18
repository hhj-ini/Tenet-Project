#pragma once
#include <unordered_set>
#include <unordered_map>
#include <mutex>
#include <Windows.h>

constexpr int MAX_MAP_NUM = 2;

class ServerSession;

class GameServerManager {
public:
	struct GameSession {
		int GameSessionId;
		int Port;
		short MapNum;
		HANDLE ProcessHandle;
		std::vector<ServerSession*> Players;
	};

	GameServerManager(int PortMin, int PortMax);

	GameSession* LaunchServer();

private:
	int AllocateAvailablePort();		// 포트풀 관리
	int AllocateAvailableSessionId();	// 포트풀 관리
	
	void ReleasePort(int Port);				// 사용하지 않는 포트 다시 리스트에 넣기
	void ReleaseSessionID(int SessionId);	// 사용하지 않는 세션id 다시 리스트에 넣기

	void RemoveSession(int SessionId);		// 종료된 세션은 세션 리스트에서 삭제

	HANDLE SpawnServerProcess(int Port, int MapIndex);	// 서버 프로세스 생성

	void ProcessWatcher(HANDLE ProcessHandle, int Port, int SessionId);	// 서버 프로세스 종료 관리
	
	struct ProcessInfo {
		GameServerManager* Manager;
		HANDLE ProcessHandle;
		int Port;
		int SessionId;
	};

	static void CALLBACK OnProcessExit(void* lpParameter, BOOLEAN TimerOrWaitFired);

private:
	std::unordered_set<int> AvailablePorts;
	std::mutex PortLock;

	std::unordered_set<int> AvailableSessionId;
	std::mutex SessionIdLock;

	std::unordered_map<int, GameSession*> SessionList;
	std::mutex SessionListLock;

	int PortMin;
	int PortMax;
};