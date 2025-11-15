#pragma once

#include "Vector2f.h"
#pragma comment(lib, "Ws2_32.lib")

struct KeyPressPacket
{
	int clientId; // ID unique du client
	int keyCode;  // Code de la touche
};

struct PacketDataPos {
	// int receivedId;
	Vector2f newPos;
};

class ClientUDP
{
public:
	sockaddr_in ServeurAddr;
	SOCKET ClientSocket;
	int ClientId;
	ClientUDP() = default;
	int CreateClientSocketAndGetId(const char* IP, int port, const char* pseudo);
	void serializeKeyPressPacket(const KeyPressPacket& packet, char* buffer);
	void SendInputToServer(int ClientID, int keycode);
	void SendInputProjectileToServer(int ClientID, int keycode, Vector2f posPlayer, Vector2f posTarget);
	void ReceivePlayerPositions();
	int CloseClientSocket();
};