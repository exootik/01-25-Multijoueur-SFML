#include "pch.h"
#include "ClientUDP.h"
#include "GameScene.h"
#include "Player.h"

int ClientUDP::CreateClientSocketAndGetId(const char* IP, int port, const char* pseudo)
{
	std::cout << "CreateClientSocketAndGetId COMMENCE" << std::endl;

	WSADATA data;
	if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
	{
		std::cout << "Erreur initialisation WinSock" << std::endl;
		return -1;
	}

	ClientSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	sockaddr_in dst;
	dst.sin_family = AF_INET;
	dst.sin_port = htons(port);
	if (inet_pton(AF_INET, IP, &dst.sin_addr) <= 0)
	{
		std::cout << "finding adress failed" << std::endl;
		return -2;
	}
	ServeurAddr = dst;

	int messageType = 1;
	char buffer[sizeof(int) + 50];
	memcpy(buffer, &messageType, sizeof(int));
	// strncpy(buffer + sizeof(int), pseudo, 50);
	strncpy_s(buffer + sizeof(int), sizeof(buffer) - sizeof(int), pseudo, _TRUNCATE);


	if (sendto(ClientSocket, buffer, sizeof(int) + strlen(pseudo) + 1, 0, reinterpret_cast<const sockaddr*>(&dst), sizeof(dst)) < 0)
	{
		std::cout << "sending failed" << std::endl;
		return -3;
	}

	// char clientId[1400];
	int receivedId;
	int dstlen = sizeof(dst);

	// if (recvfrom(ClientSocket, clientId, 1500, 0, reinterpret_cast<sockaddr*>(&dst), &dstlen) <= 0)
	if (recvfrom(ClientSocket, (char*)&receivedId, 1500, 0, reinterpret_cast<sockaddr*>(&dst), &dstlen) <= 0)
	{
		std::cout << "receiving failed" << std::endl;
		return -4;
	}
	else
	{
		ClientId = receivedId;
		std::cout << "Id de client attribué : " << receivedId << std::endl;
	}
	std::cout << "CreateClientSocketAndGetId FINI" << std::endl;
	return 0;
}

void ClientUDP::serializeKeyPressPacket(const KeyPressPacket& packet, char* buffer)
{
	memcpy(buffer, &packet, sizeof(KeyPressPacket));
}

void ClientUDP::SendInputToServer(int ClientID, int keycode)
{
	std::cout << "SendInputToServer COMMENCE" << std::endl;

	int messageType = 2; // Type 2 = Input du joueur
	char buffer[sizeof(int) * 3]; // [messageType] + [ClientID] + [keycode]

	memcpy(buffer, &messageType, sizeof(int));
	memcpy(buffer + sizeof(int), &ClientID, sizeof(int));
	memcpy(buffer + 2 * sizeof(int), &keycode, sizeof(int));

	if (sendto(ClientSocket, buffer, sizeof(buffer), 0, (sockaddr*)&ServeurAddr, sizeof(ServeurAddr)) < 0)
	{
		std::cout << "sending input failed" << std::endl;
	}
	std::cout << "SendInputToServer FINI" << std::endl;
}

void ClientUDP::SendInputProjectileToServer(int ClientID, int keycode, Vector2f posPlayer, Vector2f posTarget)
{
	std::cout << "SendInputProjectileToServer COMMENCE" << std::endl;

	int messageType = 3; // Type 2 = Input du joueur
	char buffer[sizeof(int) * 5]; // [messageType] + [ClientID] + [keycode] + [posPlayer] + [posTarget]

	memcpy(buffer, &messageType, sizeof(int));
	memcpy(buffer + sizeof(int), &ClientID, sizeof(int));
	memcpy(buffer + 2 * sizeof(int), &keycode, sizeof(int));
	memcpy(buffer + 3 * sizeof(int), &posPlayer, sizeof(Vector2f));
	memcpy(buffer + 3 * sizeof(int) + sizeof(Vector2f), &posTarget, sizeof(Vector2f));

	if (sendto(ClientSocket, buffer, sizeof(buffer), 0, (sockaddr*)&ServeurAddr, sizeof(ServeurAddr)) < 0)
	{
		std::cout << "sending input projectile failed" << std::endl;
	}
	std::cout << "SendInputProjectileToServer FINI" << std::endl;
}

// Fonction pour recevoir la position du joueur envoyée par le serveur
void ClientUDP::ReceivePlayerPositions()
{
	// Tableau pour stocker plusieurs positions de joueurs
	const int MAX_PLAYERS = 100; // Limite arbitraire pour les tests
	struct PacketDataPos {
		int clientId;
		float x;
		float y;
	} data[MAX_PLAYERS];

	sockaddr_in serverAddr;
	int serverAddrLen = sizeof(serverAddr);

	// Recevoir les données depuis le serveur
	int bytesReceived = recvfrom(ClientSocket, (char*)data, sizeof(data), 0, (sockaddr*)&serverAddr, &serverAddrLen);

	if (bytesReceived <= 0)
	{
		std::cerr << "Erreur : aucune donnée reçue ou erreur réseau (" << WSAGetLastError() << ")" << std::endl;
		return;
	}

	// Calcul du nombre de joueurs reçus
	int numPlayers = bytesReceived / sizeof(PacketDataPos);
	if (bytesReceived % sizeof(PacketDataPos) != 0)
	{
		std::cerr << "Erreur : données reçues corrompues ou taille incorrecte." << std::endl;
		return;
	}

	// Mettre à jour les positions des joueurs dans la scène
	GameScene* scene = static_cast<GameScene*>(RenderManager::Get()->GetScene());
	if (!scene) {
		std::cerr << "Erreur : scène introuvable." << std::endl;
		return;
	}

	for (int i = 0; i < numPlayers; ++i)
	{
		int clientId = data[i].clientId;
		Vector2f newPos(data[i].x, data[i].y);

		// Mettre à jour la position du joueur correspondant
		Player* player = scene->GetPlayerById(clientId);
		if (player)
		{
			player->SetPosition(newPos.x,newPos.y); // Mise à jour directe de la position
		}
		else if (clientId == ClientId)
		{
			Player* newPlayer = scene->CreateEntity<Player>();
			newPlayer->OnInit(50.f, sf::Color::Blue);
			Vector2f spawnPos = scene->GetValidRandomPosition(500.f);
			newPlayer->SetPosition(spawnPos.x, spawnPos.y);
			scene->players[clientId] = newPlayer;
			scene->pPlayer = newPlayer;
			std::cout << "vous êtes joueur avec ID " << clientId << "spawn en x : " << spawnPos.x << "spawn en y : " << spawnPos.y << std::endl;
			//scene->mCamera->setSize({ 1280.f, 720.f });
			//scene->mCamera->setCenter({ newPlayer->GetPosition().x, newPlayer->GetPosition().y });
		}
		else if (clientId != ClientId)
		{
			Player* newPlayer = scene->CreateEntity<Player>();
			newPlayer->OnInit(50.f, sf::Color::Red);
			Vector2f spawnPos = scene->GetValidRandomPosition(500.f);
			newPlayer->SetPosition(spawnPos.x, spawnPos.y);
			scene->players[clientId] = newPlayer;
			std::cout << "joueur avec ID " << clientId << "spawn en x : " << spawnPos.x << "spawn en y : " << spawnPos.y << std::endl;
		}
	}
}

int ClientUDP::CloseClientSocket()
{
	closesocket(ClientSocket);
	WSACleanup();
	return 0;
}
