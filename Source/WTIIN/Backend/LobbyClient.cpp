// Fill out your copyright notice in the Description page of Project Settings.

#if !UE_SERVER
#include "Backend/LobbyClient.h"
#include <boost/bind/bind.hpp>
#include "WTIIN.h"
#include "Protocol.h"
#include "CoreMinimal.h"               // PLATFORM_EXCEPTIONS_DISABLED 정의
#include <exception>                   // std::terminate

namespace boost {
	// 헤더 선언과 동일하게 BOOST_NORETURN을 사용
	BOOST_NORETURN void throw_exception(std::exception const& e)
	{
		UE_LOG(LogTemp, Error, TEXT("Boost Exception: %s"), ANSI_TO_TCHAR(e.what()));

#if !PLATFORM_EXCEPTIONS_DISABLED
		// 에디터/PC 빌드에서는 예외 사용
		throw e;
#else
		// Android 등 예외 비활성화 플랫폼에서는 대체 처리
		FGenericPlatformMisc::RaiseException(1);
		std::terminate();
#endif
	}

	BOOST_NORETURN void throw_exception(std::exception const& e,
		boost::source_location const& loc)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Boost Exception: %s at %s:%d"),
			ANSI_TO_TCHAR(e.what()),
			ANSI_TO_TCHAR(loc.file_name()),
			loc.line());

#if !PLATFORM_EXCEPTIONS_DISABLED
		throw e;
#else
		FGenericPlatformMisc::RaiseException(1);
		std::terminate();
#endif
	}
}

LobbyClient::LobbyClient(boost::asio::io_context& io_context)
	: m_IOContext(io_context), m_Socket(io_context)
{
	m_bIsLogin = false;
}

LobbyClient::~LobbyClient()
{
	m_lock.lock();
	while (!m_SendDataQueue.empty())
	{
		delete m_SendDataQueue.front();
		m_SendDataQueue.pop_front();
	}
	m_lock.unlock();
}

void LobbyClient::Connect(boost::asio::ip::tcp::endpoint endpoint)
{
	m_nPacketBufferMark = 0;

	m_Socket.async_connect(endpoint,
		boost::bind(&LobbyClient::handle_connect, this,
			boost::asio::placeholders::error));
}

void LobbyClient::Close()
{
	if (m_Socket.is_open())
	{
		boost::system::error_code ec;
		m_Socket.shutdown(boost::asio::ip::tcp::socket::shutdown_send, ec);
		m_Socket.close();
	}
}

void LobbyClient::PostSend(const bool bImmediately, const int nSize, char* pData)
{
	char* pSendData = nullptr;

	m_lock.lock();

	if (bImmediately == false)
	{
		pSendData = new char[nSize];
		memcpy(pSendData, pData, nSize);

		m_SendDataQueue.push_back(pSendData);
	}
	else
	{
		pSendData = pData;
	}

	if (bImmediately || m_SendDataQueue.size() < 2)
	{
		boost::asio::async_write(m_Socket, boost::asio::buffer(pSendData, nSize),
			boost::bind(&LobbyClient::handle_write, this,
				boost::asio::placeholders::error,
				boost::asio::placeholders::bytes_transferred));
	}

	m_lock.unlock();
}

void LobbyClient::SendMatchingRequestPacket()
{
	CS_MATCH_PKT SendPkt;
	SendPkt.Init();
	PostSend(false, SendPkt.nSize, (char*)&SendPkt);
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
}

void LobbyClient::SendMatchingCancelPacket()
{
	CS_MATCH_CANCEL_PKT SendPkt;
	SendPkt.Init();
	PostSend(false, SendPkt.nSize, (char*)&SendPkt);
}

void LobbyClient::PostReceive()
{
	memset(&m_ReceiveBuffer, '\0', sizeof(m_ReceiveBuffer));

	m_Socket.async_read_some(
		boost::asio::buffer(m_ReceiveBuffer),
		boost::bind(&LobbyClient::handle_receive, this,
			boost::asio::placeholders::error,
			boost::asio::placeholders::bytes_transferred)
	);
}

void LobbyClient::handle_connect(const boost::system::error_code& error)
{
	if (!error)
	{
		UE_LOG(LogWTNetwork, Log, TEXT("Server Connect Success!"));

		PostReceive();
	}
	else
	{
		FString ErrorMessage(error.message().c_str());
		//UE_LOG(LogTemp, Warning, TEXT("Server Connect fail! Error No : %d / Error Message : %s"), error.value(), ErrorMessage);
	}
}

void LobbyClient::handle_write(const boost::system::error_code& error, size_t bytes_transferred)
{
	m_lock.lock();

	delete[] m_SendDataQueue.front();
	m_SendDataQueue.pop_front();

	char* pData = nullptr;

	if (!m_SendDataQueue.empty())
	{
		pData = m_SendDataQueue.front();
	}

	m_lock.unlock();

	if (pData != nullptr)
	{
		PKT_HEADER* pHeader = (PKT_HEADER*)pData;
		PostSend(true, pHeader->nSize, pData);
	}
}

void LobbyClient::handle_receive(const boost::system::error_code& error, size_t bytes_transferred)
{
	if (!error)
	{
		memcpy(&m_PacketBuffer[m_nPacketBufferMark], m_ReceiveBuffer.data(), bytes_transferred);

		int nPacketData = m_nPacketBufferMark + bytes_transferred;
		int nReadData = 0;

		while (nPacketData > 0)
		{
			if (nPacketData < sizeof(PKT_HEADER))
			{
				break;
			}

			PKT_HEADER* pHeader = (PKT_HEADER*)&m_PacketBuffer[nReadData];

			if (pHeader->nSize <= nPacketData)
			{
				ProcessPacket(&m_PacketBuffer[nReadData]);

				nPacketData -= pHeader->nSize;
				nReadData += pHeader->nSize;
			}
			else
			{
				break;
			}
		}

		if (nPacketData > 0)
		{
			char TempBuffer[MAX_RECEIVE_BUFFER_LEN]{};
			memcpy(&TempBuffer[0], &m_PacketBuffer[nReadData], nPacketData);
			memcpy(&m_PacketBuffer[0], &TempBuffer[0], nPacketData);
		}

		m_nPacketBufferMark = nPacketData;

		PostReceive();
	}
	else
	{
		if (error == boost::asio::error::eof)
		{
			UE_LOG(LogWTNetwork, Log, TEXT("Disconnected!"));
		}
		else
		{
			FString ErrorMessage(error.message().c_str());
			//UE_LOG(LogTemp, Warning, TEXT(" Error No : %d / Error Message : %s"), error.value(), ErrorMessage);
		}
	}
}

void LobbyClient::ProcessPacket(const char* pData)
{
	PKT_HEADER* pHeader = (PKT_HEADER*)pData;

	switch (pHeader->nID) {
	case LOGIN_SUCCESS_PKT_SC:
	{
		SC_LOGIN_OK_PKT* pPacket = (SC_LOGIN_OK_PKT*)pData;

		LoginOk();
		
		UE_LOG(LogWTNetwork, Log, TEXT("client login result : %s"), pPacket->bConnectSuccess ? TEXT("true") : TEXT("false"));
		break;
	}
	case MATCH_SUCCESS_SC:
	{
		SC_MATCH_OK_PKT* pPacket = (SC_MATCH_OK_PKT*)pData;

		int32 Port = pPacket->PortNumber;
		UE_LOG(LogWTNetwork, Log, TEXT("Matching Result : %s / PORT : %d / Map : %d"), pPacket->bMatchSuccess ? TEXT("true") : TEXT("false"), Port, pPacket->MapNumber);
		
		//FString IP = TEXT("127.0.0.1:");	// 윈도우

		//FString IP = TEXT("192.168.158.72:");	// 리눅스

		//FString IP = TEXT("3.38.137.49:");	// 윈도우 ec2

		FString IP = TEXT("54.210.232.164:");	// 리눅스 ec2
		FString PortStr = FString::FromInt(Port);

		FString Address = IP + PortStr;

		if (OnMatchSuccess)
		{
			OnMatchSuccess(Address, pPacket->MapNumber);
		}
		
		break;
	}
	}

}
#endif