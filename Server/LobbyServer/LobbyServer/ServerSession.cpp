#include "ServerSession.h"
#include "LobbyServer.h"

ServerSession::ServerSession(int nSessionID, boost::asio::io_context& io_context, LobbyServer* pServer)
	: m_Socket(io_context), m_nSessionID(nSessionID), m_pServer(pServer)
{

}

ServerSession::~ServerSession()
{
	while (!m_SendDataQueue.empty())
	{
		delete[] m_SendDataQueue.front();
		m_SendDataQueue.pop_front();
	}
}

void ServerSession::Init()
{
	m_nPacketBufferMark = 0;
}

void ServerSession::PostReceive()
{
	std::cout << "PostReceive - thread num : " << std::this_thread::get_id() << std::endl;

	m_Socket.async_read_some(
		boost::asio::buffer(m_ReceiveBuffer),
		boost::bind(&ServerSession::handle_receive, this,
			boost::asio::placeholders::error,
			boost::asio::placeholders::bytes_transferred)
	);
}

void ServerSession::PostSend(const bool bImmediately, const int nSize, char* pData)
{
	std::cout << "PostSend - thread num : " << std::this_thread::get_id() << std::endl;

	char* pSendData = nullptr;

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

	boost::asio::async_write(m_Socket, boost::asio::buffer(pSendData, nSize),
		boost::bind(&ServerSession::handle_write, this,
			boost::asio::placeholders::error,
			boost::asio::placeholders::bytes_transferred));
}

void ServerSession::handle_write(const boost::system::error_code& error, size_t bytes_transffered)
{
	std::cout << "handle_write - thread num : " << std::this_thread::get_id() << std::endl;

	delete[] m_SendDataQueue.front();
	m_SendDataQueue.pop_front();

	if (!m_SendDataQueue.empty())
	{
		char* pData = m_SendDataQueue.front();

		PKT_HEADER* pHeader = (PKT_HEADER*)pData;
		PostSend(true, pHeader->nSize, pData);
	}
}

void ServerSession::handle_receive(const boost::system::error_code& error, size_t bytes_transferred)
{
	std::cout << "handle_receive - thread num : " << std::this_thread::get_id() << std::endl;
	if (!error)
	{
		memcpy(&m_PacketBuffer[m_nPacketBufferMark], m_ReceiveBuffer.data(), bytes_transferred);

		size_t nPacketData = m_nPacketBufferMark + bytes_transferred;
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
				m_pServer->ProcessPacket(m_nSessionID, &m_PacketBuffer[nReadData]);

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
			std::cout << "Disconnected" << std::endl;
		}
		else
		{
			std::cout << "error No : " << error.value() << " error Message: " << error.message() << std::endl;
		}

		m_pServer->CloseSession(m_nSessionID);
	}


}
