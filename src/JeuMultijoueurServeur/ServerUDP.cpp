#include "pch.h"
#include "ServerUDP.h"
#include "Player.h"
#include "Vector2f.h"
#include "ServerApp.h"
#pragma comment(lib, "Ws2_32.lib")

int ServerUDP::generateClientId()
{
	currentid += 1;
	return currentid;
}

int ServerUDP::CreateServerSocketAddrAndBind(int port)
{
	WSADATA data;
	if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
	{
		std::cout << "Erreur initialisation WinSock" << std::endl;
		return -1;
	}
	ServerSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	sockaddr_in serverAddr{};
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(port);
	serverAddr.sin_addr.s_addr = INADDR_ANY;
	// return 0;

	if (bind(ServerSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) != 0)
	{
		std::cout << "binding failed" << std::endl;
	}
	std::cout << "CreateServerSocketAddrAndBind FINI" << std::endl;

	return 0;
}

int ServerUDP::ReceiveMessages()
{
	std::cout << "ReceiveMessages COMMENCE" << std::endl;
	while (true)
	{

		char buffer[1400];
		sockaddr_in clientAddr{};
		socklen_t clientAddrLen = sizeof(clientAddr);

		if (recvfrom(ServerSocket, buffer, sizeof(buffer), 0, (sockaddr*)&clientAddr, &clientAddrLen) < 0)
		{
			std::cout << "Erreur de réception" << std::endl;
			continue;
		}
		else
		{
			int messageType;
			memcpy(&messageType, buffer, sizeof(int));

			if (messageType == 1)
			{

				char clientIp[INET_ADDRSTRLEN];
				inet_ntop(AF_INET, &(clientAddr.sin_addr), clientIp, INET_ADDRSTRLEN);

				int newClientId = generateClientId();

				// Créer un ClientInfo avec un Player associé
				ClientInfo newClient;
				newClient.clientId = newClientId;
				newClient.address = clientAddr;
				newClient.player.OnInit(10.0f, Vector2f{ 100.f, 100.f });
				newClient.player.SetId(newClientId);

				clients[newClientId] = newClient;

				sendto(ServerSocket, (char*)&newClientId, sizeof(newClientId), 0,
					(sockaddr*)&clientAddr, clientAddrLen);

				std::cout << "Nouveau client connecté : " << "ID "  << newClientId << " Buffer :" << buffer << ")\n";

				// Ajoute le joueur à la liste d'entités
				if (serverApp)
				{
					serverApp->AddEntity(&clients[newClientId].player);
				}
			}

			else if (messageType == 2)
			{
				int clientId, input;
				memcpy(&clientId, buffer + sizeof(int), sizeof(int));
				memcpy(&input, buffer + sizeof(int) * 2, sizeof(int));
				if (clients.find(clientId) != clients.end())
				{
					clients[clientId].player.Move(input); 

					Vector2f newPosPlayer = clients[clientId].player.GetPosition();

				}
				
			}
			else if (messageType == 3)
			{
				int clientId, input;
				Vector2f posPlayer, posTarget;
				memcpy(&clientId, buffer + sizeof(int), sizeof(int));
				memcpy(&input, buffer + sizeof(int) * 2, sizeof(int));
				memcpy(&posPlayer, buffer + sizeof(int) * 3, sizeof(Vector2f));
				memcpy(&posTarget, buffer + sizeof(int) * 3 + sizeof(Vector2f), sizeof(Vector2f));

				if (clients.find(clientId) != clients.end())
				{
					ProjectileInfo newProjectile;
					newProjectile.ownerId = clientId;
					newProjectile.projectile.OnInit(15.f, { posPlayer });
					newProjectile.projectile.InitVelocity(posPlayer, posTarget);
					projectiles.push_back(newProjectile);

					// Ajoute le projectile à la liste des entités
					/*if (serverApp)
					{
						serverApp->AddEntity(&projectiles.back().projectile);
					}*/
					std::cout << "posPlayer :  " << posPlayer.x << " " << posPlayer.y << "posTarget :  " << posTarget.x << " " << posTarget.y << std::endl;
				}

			}
		}
	}
	std::cout << "ReceiveMessages FINI" << std::endl;
	return 0;
}

// Fonction pour envoyer la position mise à jour au client
void ServerUDP::SendPlayerPosition()
{
	// Préparer un tableau de données contenant les positions de tous les joueurs
	std::vector<PacketDataPos> allPlayerData;
	for (const auto& [clientId, clientInfo] : clients)
	{
		PacketDataPos playerData;
		playerData.clientId = clientId;
		playerData.newPos = clientInfo.player.GetPosition();
		allPlayerData.push_back(playerData);
	}

	// Envoyer ces données à tous les clients
	for (const auto& [clientId, clientInfo] : clients)
	{
    
		sockaddr_in clientAddr = clientInfo.address;

		int bytesSent = sendto(ServerSocket,reinterpret_cast<char*>(allPlayerData.data()), allPlayerData.size() * sizeof(PacketDataPos), 0,(sockaddr*)&clientAddr,sizeof(clientAddr));

		if (bytesSent == SOCKET_ERROR)
		{
			std::cerr << "Erreur lors de l'envoi des positions au client (ID: " << clientId
				<< ") : " << WSAGetLastError() << std::endl;
		}

	}
}

void ServerUDP::deserializeKeyPressPacket(const char* buffer, KeyPressPacket& packet) 
{
	memcpy(&packet, buffer, sizeof(KeyPressPacket));
}

int ServerUDP::CloseSocket()
{
	closesocket(ServerSocket);
	WSACleanup();
	return 0;
}