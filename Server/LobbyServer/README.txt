윈도우/리눅스 환경 변경시 신경써야 함.

1. WTGameInstance.cpp 의 SendLogin() 함수 내부 endpoint.
 어떤 환경이냐에 따라 ip 설정해주어야 함.

2. LobbyClient.cpp (언리얼 소스의 BackEnd 폴더 내부에 존재)
 의 ProcessPacket() 함수에서 IP 설정 확인 필요!!


===

노트북/데스크탑 환경 변경시 신경써야 함.

1. LobbyServer 파일의 GameServerManager.cpp 의 SpawnServerProcess(int Port)
에서 서버 실행파일의 경로 설정 환경에 맞게 설정필요