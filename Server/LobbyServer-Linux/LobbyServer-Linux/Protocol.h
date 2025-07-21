#pragma once
#pragma once
#include <iostream>

const unsigned short PORT = 31400;

const int MAX_NAME_LEN = 7;
const int MAX_RECEIVE_BUFFER_LEN = 512;


const short LOGIN_PKT_CS = 1;
const short LOGIN_SUCCESS_PKT_SC = 2;
const short MATCH_REQUEST_CS = 3;
const short MATCH_SUCCESS_SC = 4;
const short MATCH_CANCEL_CS = 5;

struct PKT_HEADER {
	unsigned char nID;
	unsigned char nSize;
};

struct CS_LOGIN_PKT : PKT_HEADER
{
	void Init()
	{
		nID = LOGIN_PKT_CS;
		nSize = sizeof(CS_LOGIN_PKT);
		memset(szName, 0, MAX_NAME_LEN);
	}

	char szName[MAX_NAME_LEN];
};

struct SC_LOGIN_OK_PKT : PKT_HEADER
{
	void Init()
	{
		nID = LOGIN_SUCCESS_PKT_SC;
		nSize = sizeof(SC_LOGIN_OK_PKT);
		bConnectSuccess = false;	// 성공하면 true 로 바꿔서 클라이언트에 보내기.
	}

	bool bConnectSuccess;
};

struct CS_MATCH_PKT : PKT_HEADER
{
	void Init()
	{
		nID = MATCH_REQUEST_CS;
		nSize = sizeof(CS_MATCH_PKT);
	}
};

struct SC_MATCH_OK_PKT : PKT_HEADER
{
	void Init()
	{
		nID = MATCH_SUCCESS_SC;
		nSize = sizeof(SC_MATCH_OK_PKT);
		bMatchSuccess = false;
		PortNumber = 0;
		MapNumber - 0;
	}

	bool bMatchSuccess;
	unsigned short PortNumber;
	unsigned short MapNumber;
};

struct CS_MATCH_CANCEL_PKT : PKT_HEADER
{
	void Init()
	{
		nID = MATCH_CANCEL_CS;
		nSize = sizeof(CS_MATCH_CANCEL_PKT);
	}
};