// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameInstance.h"
#if !UE_SERVER
#include "Backend/LobbyClient.h"
#endif
#include "Kismet/GameplayStatics.h"
#include "WTIIN.h"


void UWTGameInstance::Init()
{
	Super::Init();
#if !UE_SERVER
	SendLogin();

	Client->OnMatchSuccess = [this](const FString& InAddress, const short InMapId)
	{
			AsyncTask(ENamedThreads::GameThread, [this, InAddress, InMapId]()
				{
					OnMatchSuccess.Broadcast(InMapId);
					FTimerHandle OpenLevelHandle;
					GetWorld()->GetTimerManager().SetTimer(OpenLevelHandle, FTimerDelegate::CreateLambda([this, InAddress]() {
						UE_LOG(LogWTNetwork, Log, TEXT("Connecting To Dediserver"));
						GetFirstLocalPlayerController()->ClientTravel(InAddress, ETravelType::TRAVEL_Absolute);
						//UGameplayStatics::OpenLevel(this, FName(*Address), true);
						bMatcingReqeustState = false;
						}), 5.0f, false);
				});
	};
#endif
}


void UWTGameInstance::Shutdown()
{
	Super::Shutdown();
#if !UE_SERVER
	SendQuitGame();
#endif
}

void UWTGameInstance::SendMatchingPacket()
{
#if !UE_SERVER
	if (!bMatcingReqeustState)
	{
		Client->SendMatchingRequestPacket();
		bMatcingReqeustState = true;
	}
#endif
}

void UWTGameInstance::SendMatchingCancelPacket()
{
#if !UE_SERVER
	Client->SendMatchingCancelPacket();
	bMatcingReqeustState = false;
#endif
}


void UWTGameInstance::SendQuitGame()
{
#if !UE_SERVER
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);

	if (bMatcingReqeustState)
	{
		Client->SendMatchingCancelPacket();
	}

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
#endif
}

void UWTGameInstance::SendLogin()
{
#if !UE_SERVER
	if (Client || IOContext || IOThread)
	{
		UE_LOG(LogWTNetwork, Warning, TEXT("SendLogin - Already Initialized"));
		return;
	}

	IOContext = std::make_shared<boost::asio::io_context>();

	//boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::make_address("127.0.0.1"), PORT);	// 윈도우

	//boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::make_address("192.168.158.72"), PORT);		// 우분투 리눅스

	//boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::make_address("3.38.137.49"), PORT);	// 윈도우 ec2

	boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::make_address("43.203.192.88"), PORT);	// 리눅스 ec2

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
#endif
}
