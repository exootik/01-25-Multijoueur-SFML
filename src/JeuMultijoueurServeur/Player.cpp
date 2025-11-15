#include "pch.h"
#include "Player.h"
#include "Entity.h"
#include "Projectile.h"
#include "GameManager.h"
#include "ServerApp.h"

Player::Player() 
{

}

void Player::OnInit(float radius, Vector2f position)
{
	healthPoint = 3;
	mSpeedPlayer = 5;
	lastShootTime = 0.0f;
	shootCooldown = 1.0f;

	Init(radius, position);
}

void Player::OnUpdate()
{
	// std::cout << "OnUpdate du Player" << std::endl;

}

void Player::OnCollision(Entity* collidedWith)
{
	if (IsTag(GameManager::Tag::PLAYER))
	{
		if (collidedWith->IsTag(GameManager::Tag::PROJECTILEENEMY))
		{
			healthPoint = healthPoint - 1;
			collidedWith->Destroy();
		}
	}
	if (IsTag(GameManager::Tag::PLAYERENEMY))
	{
		if (collidedWith->IsTag(GameManager::Tag::PROJECTILE))
		{
			healthPoint = healthPoint - 1;
			collidedWith->Destroy();
		}
	}
}

void Player::OnDestroy()
{

}

void Player::Move(int mInput)
{
	if (mInput == 39|| mInput == 68  && GetPosition().x < 3000)
	{
		SetPosition(Vector2f{ GetPosition().x + mSpeedPlayer, GetPosition().y }); // D
		std::cout << "Droite" << std::endl;
	}
	if (mInput == 37 || mInput == 81 && GetPosition().x > 0)
	{
		SetPosition(Vector2f{ GetPosition().x - mSpeedPlayer, GetPosition().y }); // Q
		std::cout << "Gauche" << std::endl;

	}
	if (mInput == 40 || mInput == 83 && GetPosition().y < 2000)
	{
		SetPosition(Vector2f{ GetPosition().x, GetPosition().y + mSpeedPlayer }); // S
		std::cout << "Bas" << std::endl;

	}
	if (mInput == 38 || mInput == 90 && GetPosition().y > 0)
	{
		SetPosition(Vector2f{ GetPosition().x, GetPosition().y - mSpeedPlayer }); // Z
		std::cout << "Haut" << std::endl;

	}
}

void Player::Shoot(const Vector2f& playerPos, const Vector2f& targetPos)
{
	std::cout << "Fonction Shoot commence " << std::endl;
	float currentTime = ServerApp::Get()->GetTotalTime();

	if (currentTime - lastShootTime < shootCooldown)
	{
		return;
	}	
	std::cout << currentTime << std::endl;

	lastShootTime = currentTime;

	/*if (mServer)
	{
		mServer->AddProjectile(GetId(), playerPos, targetPos);
	}*/
}
