#pragma once
#include <unordered_map>
#include "player.h"
#include "Projectile.h"

class ServerApp;
struct KeyPressPacket
{
    int clientId; // ID unique du client
    int keyCode;  // Code de la touche
};

struct ClientInfo
{
    sockaddr_in address; // Adresse IP + port du client
    int clientId;   // Identifiant unique
    Player player;
};


struct PacketDataPos 
{
    int clientId;    // Identifiant unique du joueur
    Vector2f newPos; // Nouvelle position (x, y)
};
struct ProjectileInfo
{
    Projectile projectile;  // Objet Projectile
    int ownerId;            // ID du joueur qui a tiré
};

struct PacketDataPosOfPlayer {
    Vector2f newPos;
};


class ServerUDP
{
public:
    ServerUDP(ServerApp* app) : serverApp(app) {}
    SOCKET ServerSocket;
    std::unordered_map<int, ClientInfo> clients;
    std::vector<ProjectileInfo> projectiles;
    int currentid = 0;

    int generateClientId();
    int CreateServerSocketAddrAndBind(int port);
    int ReceiveMessages();

    void SendPlayerPosition();
    //void SendProjectilesPosition();
    void deserializeKeyPressPacket(const char* buffer, KeyPressPacket& packet);
    int CloseSocket();

private:
    ServerApp* serverApp;
};