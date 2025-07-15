#include "LobbyClient.h"

class GameInstance {
public:
	void Init();
	
	void SendMatchingPacket();

	void SendMatchingCancelPacket();

	void SendQuitGame();

	void SendLogin();

	void Run();

private:
	std::unique_ptr<LobbyClient> Client;
	std::shared_ptr<boost::asio::io_context> IOContext;
	std::unique_ptr<std::thread> IOThread;
};