#include "pch.h"
#include "GameScene.h"
#include "Entity.h"
#include "Player.h"
#include "Projectile.h"
#include "Obstacle.h"

#include "InputManager.h"
#include "ClientUDP.h"

GameScene::GameScene()
{

}
void GameScene::OnInitialize()
{
	std::string ip;
	std::string pseudo;
	int port;
	std::cout << "Enter IP : ";
	std::cin >> ip;
	std::cout << "Enter port : ";
	std::cin >> port;
	std::cout << "Enter pseudo : ";
	std::cin >> pseudo;
	std::cout << "Chargement de GameScene" << std::endl;
	CUDP = new ClientUDP;
	CUDP->CreateClientSocketAndGetId(ip.c_str(), port, pseudo.c_str());
	//CUDP->CreateClientSocketAndGetId("192.168.1.17", 6666, "melias");
	inputManager = new InputManager();
	const float safeDistance = 500.f;
	const float mapWidth = 3000.f;
	const float mapHeigth = 2000.f;

	//pPlayer = nullptr;
	// INIT PLAYER

	//SpawnEntity(pPlayer, sf::Color::Blue, 50.f, safeDistance);
	//pPlayer->SetTag(GameScene::Tag::PLAYER);

	//// INIT PLAYER ENEMY 
	////for (int i = 0; i < players.size(); i++)
	//for (int i = 0; i < 5; i++)
	//{
	//	Player* pPlayerEnemy = nullptr;
	//	SpawnEntity(pPlayerEnemy, sf::Color::Red, 50.f, safeDistance);
	//	pPlayerEnemy->SetTag(GameScene::Tag::PLAYERENEMY);
	//}

	//// INIT OBSTACLE
	float posObstacleX;
	float posObstacleY;
	float radiusObstacle;
	for (int i = -1; i < 5; i++)
	{
		posObstacleY = i * 400;
		for (int u = -1; u < 7; u++)
		{
			posObstacleY = posObstacleY + GetRandomInt(0, 400);
			posObstacleX = u * 500 + GetRandomInt(0, 300);
			radiusObstacle = GetRandomInt(20, 40);
			pObstacle = CreateEntity<Obstacle>();
			pObstacle->OnInit(radiusObstacle, sf::Color::Green);
			pObstacle->SetPosition(posObstacleX, posObstacleY);
		}
	}

	//// INIT CAMERA
	//mCamera.setSize({ 1280.f, 720.f });
	//mCamera.setCenter({ pPlayer->GetPosition().x, pPlayer->GetPosition().y });
}

GameScene::~GameScene()
{
	delete inputManager; // Libère la mémoire allouée
	inputManager = nullptr;
}

void GameScene::OnUpdate()
{
	inputManager->Update();

	//// DEPLACEMENT JOUEUR
	//// ANCIENNE VERSION
	// if (inputManager->GetKeyState(0x5A) == DOWN) pPlayer->Move(4);//z
	// if (inputManager->GetKeyState(0x53) == DOWN) pPlayer->Move(3);//s
	// if (inputManager->GetKeyState(0x51) == DOWN) pPlayer->Move(2);//q
	// if (inputManager->GetKeyState(0x44) == DOWN) pPlayer->Move(1);//d
	
	// NOUVELLE VERSION 
												 // sendTo l'entité conecerné + la fonction concerné + le/les paramètres
	if (inputManager->GetKeyState(0x5A) == DOWN) // sendTo pPlayer + Move() + 4;
	{
		CUDP->SendInputToServer(CUDP->ClientId, 0x5A);
	}
	if (inputManager->GetKeyState(0x53) == DOWN) // sendTo pPlayer + Move() + 3;
	{
		CUDP->SendInputToServer(CUDP->ClientId, 0x53);
	}
	if (inputManager->GetKeyState(0x51) == DOWN) // sendTo pPlayer + Move() + 2;
	{
		CUDP->SendInputToServer(CUDP->ClientId, 0x51);
	}
	if (inputManager->GetKeyState(0x44) == DOWN) // sendTo pPlayer + Move() + 1;
	{
		CUDP->SendInputToServer(CUDP->ClientId, 0x44);
	}

	//// TIR JOUEUR
		// ANCIENNE VERSION
	//if (inputManager->GetKeyState(VK_LBUTTON) == PUSH)
	//{
	//	// Position souris :
	//	RenderManager* RenderManager = RenderManager::Get();
	//	sf::RenderWindow* window = RenderManager->GetWindow2();
	//	sf::Vector2i mousePosition = sf::Mouse::getPosition(*window);
	//	Vector2f mousePositionF(static_cast<float>(mousePosition.x) + pPlayer->GetPosition().x - 640, static_cast<float>(mousePosition.y) + pPlayer->GetPosition().y - 360);
	//	pPlayer->Shoot(mousePositionF);
	//}
	//// NOUVELLE VERSION
	//if (inputManager->GetKeyState(VK_LBUTTON) == PUSH)
	//{
	//	// Position souris :
	//	RenderManager* RenderManager = RenderManager::Get();
	//	sf::RenderWindow* window = RenderManager->GetWindow2();
	//	sf::Vector2i mousePosition = sf::Mouse::getPosition(*window);
	//	Vector2f mousePositionF(static_cast<float>(mousePosition.x) + pPlayer->GetPosition().x - 640, static_cast<float>(mousePosition.y) + pPlayer->GetPosition().y - 360);
	//	// SendTo pPlayer + Shoot() + mousPositionF
	//	// CUDP->SendInputProjectileToServer(CUDP->ClientId, VK_LBUTTON, pPlayer->GetPosition(), mousePositionF);

	//}

	//// CAMERA 
	//if (GetPlayerById(CUDP->ClientId)!=nullptr)
	//{
	//	mCamera->setCenter({ GetPlayerById(CUDP->ClientId)->GetPosition().x, GetPlayerById(CUDP->ClientId)->GetPosition().y });
	//	std::cout << "Camera centered" << std::endl;
	//}

	//RenderManager::Get()->GetWindow2()->setView(mCamera);

	//// ACTUALISATION DE TOUTE LES POSITIONS :
	//// recv entité concerné + nouvelle position
	//// recv pPlayer + newPos
	//// recv pProjectile + newPos

	//// pPlayer->MoveClient(newPos);
	//// pProjectile->MoveClient(newPos);

	// CUDP->ReceivePlayerPosition();

}

int GameScene::GetRandomInt(int min, int max)
{
	static std::random_device rd;
	static std::mt19937 gen(rd());

	std::uniform_int_distribution<> distrib(min, max);
	return distrib(gen);
}

bool GameScene::IsPositionValid(const Vector2f& randomPos, float safeDistance)
{
	for (const auto& pair : players) // Parcours des joueurs dans la map
	{
		Player* player = pair.second; // Récupération du joueur
		if (player)
		{
			Vector2f otherPos = player->GetPosition();
			float distance = (otherPos.x - randomPos.x) * (otherPos.x - randomPos.x) +
				(otherPos.y - randomPos.y) * (otherPos.y - randomPos.y);

			if (distance < safeDistance * safeDistance)
			{
				return false; // Position trop proche d'un autre joueur
			}
		}
	}
	return true; // Position valide
}

Vector2f GameScene::GetValidRandomPosition(float safeDistance)
{
	bool validPos = false;
	Vector2f randomPos;

	while (!validPos)
	{
		randomPos.x = GetRandomInt(0, 3000);
		randomPos.y = GetRandomInt(0, 2000);

		validPos = IsPositionValid(randomPos, safeDistance);
	}
	return randomPos;
}

Player* GameScene::GetPlayerById(int clientId)
{
	auto it = players.find(clientId);
	if (it != players.end())
	{
		return it->second;
	}
	return nullptr; // Retourne nullptr si le joueur n'existe pas
}
void GameScene::SpawnEntity(Player*& entity, const sf::Color& color, float radius, float safeDistance)
{
    entity = CreateEntity<Player>();
    entity->OnInit(radius, color);

    Vector2f validPosition = GetValidRandomPosition(safeDistance);
    entity->SetPosition(validPosition.x, validPosition.y);

    //if (clientId != -1)
    //{
    //    players[clientId] = entity; // Ajoute le joueur à la map
    //}
}

ClientUDP* GameScene::GetCUDP()
{
	return CUDP;
}
