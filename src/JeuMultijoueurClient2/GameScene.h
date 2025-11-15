#pragma once

#include "SceneManager.h"
#include "Vector2f.h"
class ClientUDP;
class InputManager;
class Player;
class Projectile;
class Obstacle;
class GameScene : public SceneManager
{

public:
	enum Tag
	{
		PLAYER,
		PLAYERENEMY,
		PROJECTILE,
		PROJECTILEENEMY,
		OBSTACLE
	};
	GameScene();
	~GameScene();
	void OnInitialize() override;
	void OnUpdate() override;
	int GetRandomInt(int min, int max);
	bool IsPositionValid(const Vector2f& randomPos, float safeDistance);
	Vector2f GetValidRandomPosition(float safeDistance);
	void SpawnEntity(Player*& entity, const sf::Color& color, float radius, float safeDistance);
	ClientUDP* GetCUDP();

	Player* GetPlayer() { return pPlayer; }
	Player* GetPlayerById(int clientId); // Récupère un joueur par son ID

	std::unordered_map<int, Player*> players; // Map des joueurs avec leur ID
	sf::View* mCamera;
	Player* pPlayer;
private:
	Player* pPlayerEnemy;
	Projectile* pProjectile;
	Obstacle* pObstacle;
	InputManager* inputManager;
	ClientUDP* CUDP;


};