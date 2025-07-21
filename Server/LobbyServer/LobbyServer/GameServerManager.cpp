#include "GameServerManager.h"
#include <iostream>
#include <numeric>
#include <sstream>
#include <random>

std::default_random_engine dre;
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

	int MapIndex = RandMap(dre);
	HANDLE hProcess = SpawnServerProcess(PortNum, MapIndex);
	if (!hProcess)
	{
		std::cout << "SpawnServerProcess failed - " << GetLastError() << std::endl;
		delete GS;
		return nullptr;
	}

	GS->Port = PortNum;
	GS->MapNum = MapIndex;
	GS->GameSessionId = AllocateAvailableSessionId();
	GS->ProcessHandle = hProcess;
	SessionList.insert(std::make_pair(GS->GameSessionId, GS));

	ProcessWatcher(hProcess, GS->Port, GS->GameSessionId);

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
	delete SessionList[SessionId];
	SessionList.erase(SessionId);
	std::cout << "Remove Complete. Sessoin ID: " << SessionId << std::endl;
}

HANDLE GameServerManager::SpawnServerProcess(int Port, int MapIndex)
{
	std::string MapName;
	if (1 == MapIndex)
	{
		MapName = "/Game/WTIIN/Level/Maps/20250510";
	}
	else
	{
		MapName = "/Game/WTIIN/Level/Maps/Desert";
	}
	

	std::stringstream ss;
	//ss << "\"C:\\Users\\WhaleTek_MK2\\Desktop\\WTIIN\\tenet-project\\Packed\\20250719\\WindowsServer\\WTIINServer.exe\" " << MapName <<  " -log -port=" << Port;	// 데탑
	//ss << "\"C:\\Users\\USER\\Documents\\Unreal Projects\\WT\\tenet-project\\Packed\\20250719\\WindowsServer\\WTIINServer.exe\" " << MapName << " -log -port=" << Port;		// 놑북

	ss << "\"C:\\Users\\Administrator\\Desktop\\WindowsServer\\WTIINServer.exe\" " << MapName << " -log -port=" << Port;	// 윈도우 ec2

	std::string command = ss.str();

	STARTUPINFOA StartupInfo = { sizeof(StartupInfo) };
	PROCESS_INFORMATION ProcessInfo;

	BOOL success = CreateProcessA(
		nullptr,
		(LPSTR)command.c_str(),
		nullptr, nullptr, FALSE, 0, nullptr, nullptr,
		&StartupInfo, &ProcessInfo);

	if (!success)
	{
		std::cout << "CreateProcessA False : "<< GetLastError() << std::endl;
		return nullptr;
	}
	
	CloseHandle(ProcessInfo.hThread);
	return ProcessInfo.hProcess;
}

void GameServerManager::ProcessWatcher(HANDLE ProcessHandle, int Port, int SessionId)
{	
	auto* info = new ProcessInfo{ this, ProcessHandle, Port, SessionId };

	HANDLE WaitHandle = nullptr;
	BOOL Success = RegisterWaitForSingleObject(
		&WaitHandle,
		ProcessHandle,
		OnProcessExit,
		info,
		INFINITE,
		WT_EXECUTEONLYONCE
	);

	if (!Success)
	{
		std::cout << "RegisterWaitForSingleObject Failed: " << GetLastError() << std::endl;
		delete info;
		CloseHandle(ProcessHandle);
	}
}

void GameServerManager::OnProcessExit(void* lpParameter, BOOLEAN TimerOrWaitFired)
{
	auto* info = reinterpret_cast<GameServerManager::ProcessInfo*>(lpParameter);

	CloseHandle(info->ProcessHandle);

	info->Manager->ReleasePort(info->Port);
	info->Manager->RemoveSession(info->SessionId);
	info->Manager->ReleaseSessionID(info->SessionId);

	std::cout << "Process end. Portnum : " << info->Port << ", SessionId: " << info->SessionId << std::endl;

	delete info;
}


