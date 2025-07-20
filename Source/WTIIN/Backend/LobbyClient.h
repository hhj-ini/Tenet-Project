// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#if !UE_SERVER
#include <array>
#include <deque>
#include <boost/asio.hpp>
#include "Protocol.h"
/**
 * 
 */
class WTIIN_API LobbyClient
{
public:
	LobbyClient(boost::asio::io_context& io_context);
	~LobbyClient();

	bool IsConnecting() { return m_Socket.is_open(); }

	void LoginOk() { m_bIsLogin = true; }
	bool IsLogin() { return m_bIsLogin; }

	void Connect(boost::asio::ip::tcp::endpoint endpoint);

	void Close();

	void PostSend(const bool bImmediately, const int nSize, char* pData);

	void SendMatchingRequestPacket();

	void SendMatchingCancelPacket();

	std::function<void(const FString Address, const short MapId)> OnMatchSuccess;	// GameInstace 에서 사용할 콜백 함수

private:
	void PostReceive();

	void handle_connect(const boost::system::error_code& error);

	void handle_write(const boost::system::error_code& error, size_t bytes_transferred);

	void handle_receive(const boost::system::error_code& error, size_t bytes_transferred);

	void ProcessPacket(const char* pData);

private:
	boost::asio::io_context& m_IOContext;
	boost::asio::ip::tcp::socket m_Socket;

	std::array<char, 512> m_ReceiveBuffer;

	int m_nPacketBufferMark;
	char m_PacketBuffer[MAX_RECEIVE_BUFFER_LEN * 2];

	std::deque<char*> m_SendDataQueue;

	bool m_bIsLogin;

	std::mutex m_lock;

};
#endif