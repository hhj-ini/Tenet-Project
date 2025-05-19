#pragma once
#include <iostream>

const unsigned short PORT = 31400;

const int MAX_NAME_LEN = 7;
const int MAX_RECEIVE_BUFFER_LEN = 512;


const short LOGIN_PKT_CS = 1;
const short LOGIN_SUCCESS_PKT_SC = 2;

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