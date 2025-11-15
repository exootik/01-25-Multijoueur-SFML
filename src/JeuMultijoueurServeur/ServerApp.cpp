#include "pch.h"
#include "ServerApp.h"

ServerApp::ServerApp()
{
    std::cout << "ServerApp instancié !" << std::endl;

    mSysTime = 0;
    mElapsedTime = 0.0f;
    mTotalTime = 0.0f;
    SUDP = new ServerUDP(this);
    SUDP->CreateServerSocketAddrAndBind(6666);
    // Création d'un joueur pour l'exemple
    //Player* pPlayer = new Player();
    //pPlayer->OnInit(10.0f, { 100.0f, 100.0f }); // Rayon 10, position initiale (100, 100)

    //entities.push_back(pPlayer); // Ajout du joueur à la liste des entités
}

//DWORD WINAPI ThreadrecvFromClient(void* pParam)
//{
//    ServUDP* currentServUDP = (ServUDP*)pParam;
//    std::cout << "thread commencé" << std::endl;
//    while (true)
//    {
//        std::cout << "boucle de thread commencée" << std::endl;
//        char buffer[1400];
//        sockaddr_in clientAddr{};
//        socklen_t clientAddrLen = sizeof(clientAddr);
//        if (recvfrom(currentServUDP->_SUDP.ServerSocket, buffer, sizeof(buffer), 0, (sockaddr*)&clientAddr, &clientAddrLen) < 0)
//        {
//            std::cout << "Erreur de réception" << std::endl;
//        }
//        else
//        {
//            char clientIp[INET_ADDRSTRLEN];
//            inet_ntop(AF_INET, &(clientAddr.sin_addr), clientIp, INET_ADDRSTRLEN);
//            std::string clientKey = std::string(clientIp) + ":" + std::to_string(ntohs(clientAddr.sin_port));
//            if (currentServUDP->_SUDP.clients.find(clientKey) == currentServUDP->_SUDP.clients.end())
//            {
//                int newClientId = currentServUDP->_SUDP.generateClientId();
//                currentServUDP->_SUDP.clients[clientKey] = { clientAddr, newClientId };
//                char bufferclientid = newClientId;
//                if (sendto(currentServUDP->_SUDP.ServerSocket, &bufferclientid, sizeof(bufferclientid), 0, (sockaddr*)&clientAddr, clientAddrLen) < 0)
//                {
//                    std::cout << "erreur de l'envoi de l'identifiant";
//                }
//                else
//                {
//                    std::cout << "Nouveau client connecté : " << clientKey << " (ID = " << newClientId << ")\n";
//                }
//            }
//            else
//            {
//                int clientId = currentServUDP->_SUDP.clients[clientKey].clientId;
//                std::cout << "Message reçu de " << clientKey << " (ID = " << clientId << "): " << buffer << "\n";
//            }
//        }
//    }
//    std::cout << "boucle terminée" << std::endl;
//    return 0;
//}

DWORD WINAPI ThreadReceiveMessages(LPVOID lpParam)
{
    ServerUDP* server = static_cast<ServerUDP*>(lpParam);
    server->ReceiveMessages();
    return 0;
}

void ServerApp::Run()
{
    HANDLE recvThread = CreateThread(nullptr, 0, ThreadReceiveMessages, SUDP, 0, nullptr);

    if (recvThread == nullptr)
    {
        std::cerr << "Erreur lors de la création du thread de réception !" << std::endl;
        return;
    }

    //HANDLE recvthread = CreateThread(nullptr, 0, ThreadrecvFromClient, (void*)0, 0, 0);
    //WaitForSingleObject(recvthread, INFINITE);
    // SUDP->ReceiveMessages();
    while (true)
    {
        ProcessInputs();  // Gestion des entrées (venant des clients)
        Update();  // Mettre à jour la logique du jeu
        SyncEntities();  // Synchroniser les données avec les clients
        if (!UpdateTime()) 
        {
            continue; // Si la mise à jour n'est pas nécessaire, on saute cette itération
        }
    }
    // WaitForSingleObject(recvThread, INFINITE);
    CloseHandle(recvThread);

}

void ServerApp::ProcessInputs()
{
    // Ici, on recevrait les entrées des clients via le réseau.
    // Ex : recevoir un mouvement et l’appliquer à un joueur.

    // Recv les input :
    // Recv l'entité conecerné + la fonction concerné + le/les paramètres
    // Recv entity + fonction + param
    // entity->fonction(param);
    // ce qui donne -> pPlayer->Move(4);     par exemple
}

void ServerApp::Update()
{
    for (Entity* entity : entities)
    {
        entity->OnUpdate();
    }

    // Mise à jour des projectiles
    /*for (ProjectileInfo& projInfo : SUDP->projectiles)
    {
        projInfo.projectile.OnUpdate();
    }*/
    // std::cout << "Update" << std::endl;
}

void ServerApp::SyncEntities()
{
    SUDP->SendPlayerPosition();
}

bool ServerApp::UpdateTime()
{
    DWORD newSysTime = timeGetTime();

    DWORD elapsedSysTime = newSysTime - mSysTime;

    if (elapsedSysTime < 5) {
        return false;
    }

    mSysTime = newSysTime;

    if (elapsedSysTime > 40) {
        elapsedSysTime = 40;
    }

    // On converti le temps écoulé en secondes
    mElapsedTime = elapsedSysTime / 1000.0f;

    mTotalTime += mElapsedTime;

    return true;
}

ServerApp* ServerApp::Get()
{
    static ServerApp instance;
    return &instance;
}