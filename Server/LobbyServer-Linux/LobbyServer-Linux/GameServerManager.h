#pragma once
#pragma once
#include <unordered_set>
#include <unordered_map>
#include <mutex>
#include <vector>
#include <sys/types.h>

constexpr int MAX_MAP_NUM = 3;

class ServerSession;

class GameServerManager {
public:
	struct GameSession {
		int GameSessionId;
		int Port;
		short MapNum;
		pid_t ProcessId;	// windows에서는 HANDLE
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

	pid_t SpawnServerProcess(int Port, int MapIndex);	// 서버 프로세스 생성, pid_t 반환

	void ProcessWatcher(pid_t ProcessId, int Port, int SessionId);	// 서버 프로세스 종료 관리

	struct ProcessInfo {
		GameServerManager* Manager;
		pid_t ProcessId;
		int Port;
		int SessionId;
	};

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