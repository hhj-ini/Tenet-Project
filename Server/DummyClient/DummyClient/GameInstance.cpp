#include "GameInstance.h"

void GameInstance::Init()
{
	SendLogin();
}

void GameInstance::SendMatchingPacket()
{
	Client->SendMatchingRequestPacket();
}

void GameInstance::SendMatchingCancelPacket()
{
	Client->SendMatchingCancelPacket();
}

void GameInstance::SendQuitGame()
{
	if (Client)
	{
		Client->Close();
		Client.reset();
	}

	if (IOContext)
	{
		IOContext->stop();
	}

	if (IOThread && IOThread->joinable())
	{
		IOThread->join();
		IOThread.reset();
	}

	IOContext.reset();
}

void GameInstance::SendLogin()
{
	if (Client || IOContext || IOThread)
	{
		std::cout << "SendLogin - Already Initialized" << std::endl;
	}

	IOContext = std::make_shared<boost::asio::io_context>();

	//boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::make_address("127.0.0.1"), PORT);	// 윈도우

	boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::make_address("192.168.158.72"), PORT);		// 우분투 리눅스

	Client = std::make_unique<LobbyClient>(*IOContext);
	Client->Connect(endpoint);

	//IOThread = std::make_unique<std::thread>([this]()
	//	{
	//		IOContext->run();
	//	});

	//if (!Client->IsLogin())
	//{
	//	CS_LOGIN_PKT SendPkt;
	//	SendPkt.Init();
	//	Client->PostSend(false, SendPkt.nSize, (char*)&SendPkt);
	//}
}

void GameInstance::Run()
{
	IOContext->run();

	if (!Client->IsLogin())
	{
		CS_LOGIN_PKT SendPkt;
		SendPkt.Init();
		Client->PostSend(false, SendPkt.nSize, (char*)&SendPkt);
	}
}
