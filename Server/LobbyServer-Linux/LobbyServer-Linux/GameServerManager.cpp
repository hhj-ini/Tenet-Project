#include "GameServerManager.h"
#include <iostream>
#include <numeric>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>
#include <thread>
#include <vector>
#include <string>
#include <random>

std::random_device rd;
std::default_random_engine dre(rd());
std::uniform_int_distribution RandMap{ 1, MAX_MAP_NUM };


GameServerManager::GameServerManager(int PortMin, int PortMax)
	: PortMin(PortMin), PortMax(PortMax)
{
	for (int i = PortMin; i <= PortMax; ++i)
	{
		AvailablePorts.insert(i);
	}

	for (int i = 1; i <= 1000; ++i)
	{
		AvailableSessionId.insert(i);
	}
}

GameServerManager::GameSession* GameServerManager::LaunchServer()
{
	GameServerManager::GameSession* GS = new GameServerManager::GameSession;
	int PortNum = AllocateAvailablePort();
	if (-1 == PortNum)
	{
		std::cout << PortNum << " - Haven't AvailablePort." << std::endl;
		delete GS;
		return nullptr;
	}

	short MapIndex = RandMap(dre);
	pid_t pid = SpawnServerProcess(PortNum, MapIndex);
	if (pid <= 0)
	{
		std::cout << "SpawnServerProcess failed - " << std::endl;
		delete GS;
		ReleasePort(PortNum);
		return nullptr;
	}

	GS->Port = PortNum;
	GS->MapNum = MapIndex;
	GS->GameSessionId = AllocateAvailableSessionId();
	GS->ProcessId = pid;
	SessionList.insert(std::make_pair(GS->GameSessionId, GS));

	std::thread watcher(&GameServerManager::ProcessWatcher, this, pid, GS->Port, GS->GameSessionId);
	watcher.detach();

	return GS;
}

int GameServerManager::AllocateAvailablePort()
{
	std::lock_guard<std::mutex> guard(PortLock);
	if (AvailablePorts.empty())
	{
		return -1;
	}
	int OutPort = *AvailablePorts.begin();
	AvailablePorts.erase(OutPort);

	return OutPort;
}

int GameServerManager::AllocateAvailableSessionId()
{
	std::lock_guard<std::mutex> guard(SessionIdLock);
	if (AvailableSessionId.empty())
	{
		return -1;
	}

	int OutSessionId = *AvailableSessionId.begin();
	AvailableSessionId.erase(OutSessionId);

	return OutSessionId;
}

void GameServerManager::ReleasePort(int Port)
{
	std::lock_guard<std::mutex> guard(PortLock);

	AvailablePorts.insert(Port);
	std::cout << "Port Release Complete. Port: " << Port << std::endl;
}

void GameServerManager::ReleaseSessionID(int SessionId)
{
	std::lock_guard<std::mutex> guard(SessionIdLock);

	AvailableSessionId.insert(SessionId);
	std::cout << "SessionId Release Complete. Sessoin ID: " << SessionId << std::endl;
}

void GameServerManager::RemoveSession(int SessionId)
{
	std::lock_guard<std::mutex> guard(SessionListLock);
	auto it = SessionList.find(SessionId);
	if (it != SessionList.end())
	{
		delete it->second;
		SessionList.erase(SessionId);
		std::cout << "Remove Complete. Sessoin ID: " << SessionId << std::endl;
	}
}

pid_t GameServerManager::SpawnServerProcess(int Port, int MapIndex)
{
	std::string MapName;
	switch (MapIndex)
	{
	case 1:
		MapName = "/Game/WTIIN/Level/Maps/Forest";
		break;
	case 2:
		MapName = "/Game/WTIIN/Level/Maps/Desert";
		break;
	case 3:
		MapName = "/Game/WTIIN/Level/Maps/City_Fix";
		break;
	}

	pid_t pid = fork();	// 부모 프로세스를 복제해서 새로운 자식 프로세스 만듦. 
	if (pid < 0)
	{
		// fork 실패
		std::cerr << "fork() failed" << std::endl;
		return -1;
	}
	else if (pid == 0)
	{
		std::string portStr = std::to_string(Port);
		
		//const char* WTServerPath = "/home/hhz/LinuxServer/WTIINServer.sh";	// 노트북 - 우분투

		const char* WTServerPath = "/home/ubuntu/LinuxServer/WTIINServer.sh";	// 노트북 - ec2
		const char* shell = "/bin/bash";
		char* args[] = { 
			const_cast<char*>("shell"),
			const_cast<char*>(WTServerPath), 
			const_cast<char*>(MapName.c_str()),
			const_cast<char*>("-log"), 
			const_cast<char*>("-port="), 
			const_cast<char*>(portStr.c_str()), 			
			nullptr};

		execv(shell, args);
		// execv 성공 시 대체되어 아래 코드 실행되지 않음.
		std::cerr << "execv() failed" << std::endl;
		_exit(EXIT_FAILURE);
	}
	return pid;
}

void GameServerManager::ProcessWatcher(pid_t ProcessId, int Port, int SessionId)
{
	int status = 0;
	pid_t ret = waitpid(ProcessId, &status, 0);

	if (ret == ProcessId)
	{
		std::cout << "Process end. Portnum: " << Port << ", SessionId: " << SessionId << std::endl;

		ReleasePort(Port);
		RemoveSession(SessionId);
		ReleaseSessionID(SessionId);
	}
	else
	{
		std::cerr << "waitpid failed or interrupted" << std::endl;
	}
}
