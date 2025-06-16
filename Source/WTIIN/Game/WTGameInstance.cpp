// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameInstance.h"
#include "Backend/LobbyClient.h"
#include "WTIIN.h"


void UWTGameInstance::Init()
{
	Super::Init();
	if (IsRunningDedicatedServer())
	{	// 데디케이티드 서버에서는 실행할 필요 없음	(PIE 에서는 제대로 작동하지 않는 구문. 어쩔수없음)
		return;
	}

	SendLogin();
}

void UWTGameInstance::Shutdown()
{
	Super::Shutdown();
	
	if (IsRunningDedicatedServer())
	{	// 데디케이티드 서버에서는 실행할 필요 없음 (PIE 에서는 제대로 작동하지 않는 구문. 어쩔수없음)
		return;
	}
	SendQuitGame();
}

void UWTGameInstance::SendMatchingPacket()
{
	Client->SendMatchingRequestPacket();
}

void UWTGameInstance::SendMatchingCancelPacket()
{
	Client->SendMatchingCancelPacket();
}

void UWTGameInstance::SendQuitGame()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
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

void UWTGameInstance::SendLogin()
{
	if (Client || IOContext || IOThread)
	{
		UE_LOG(LogWTNetwork, Warning, TEXT("SendLogin - Already Initialized"));
		return;
	}

	IOContext = std::make_shared<boost::asio::io_context>();

	boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::make_address("127.0.0.1"), PORT);

	Client = std::make_unique<LobbyClient>(*IOContext);
	Client->Connect(endpoint);

	IOThread = std::make_unique<std::thread>([this]()
		{
			IOContext->run();
		});

	if (!Client->IsLogin())
	{
		CS_LOGIN_PKT SendPkt;
		SendPkt.Init();
		Client->PostSend(false, SendPkt.nSize, (char*)&SendPkt);
	}
}
