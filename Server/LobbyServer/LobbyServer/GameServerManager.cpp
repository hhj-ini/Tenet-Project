#include "GameServerManager.h"
#include <iostream>
#include <numeric>
#include <sstream>

GameServerManager::GameServerManager(int PortMin, int PortMax)	
	: PortMin(PortMin), PortMax(PortMax)
{
	for (int i = PortMin; i <= PortMax; ++i)
	{
		AvailablePorts.insert(i);
	}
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

HANDLE GameServerManager::SpawnServerProcess(int Port)
{
	std::stringstream ss;
	ss << "C:\\Users\\WhaleTek_MK2\\Desktop\\temp\\tenet-project\\Packed\\WindowsServer\\WTIINServer.exe -log -port=" << Port;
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