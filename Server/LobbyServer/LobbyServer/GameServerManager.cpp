#include "GameServerManager.h"
#include <numeric>

GameServerManager::GameServerManager(int PortMin, int PortMax)	: PortMin(PortMin), PortMax(PortMax)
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
	return HANDLE();
}

