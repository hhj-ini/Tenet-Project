#include <sdkddkver.h>

#include "LobbyServer.h"

const int MAX_SESSION_COUNT = 100;

int main()
{
	boost::asio::io_context io_context;
	LobbyServer Server(io_context);
	Server.Init(MAX_SESSION_COUNT);

	Server.Start();

	io_context.run();

	std::cin.get();
	std::cout << "Server End" << std::endl;	
}