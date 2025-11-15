#include "pch.h"
#include "Player.h"
#include "Entity.h"
#include "Projectile.h"
#include "RenderManager.h"
#include "GameScene.h"

Player::Player()
{

}

void Player::OnInit(float radius, const sf::Color& color)
{
	healthPoint = 3;
	mSpeedPlayer = 5;
	lastShootTime = 0.0f;
	shootCooldown = 1.0f;

	Init(radius, color);
}

void Player::OnUpdate()
{

}

void Player::OnCollision(Entity* collidedWith)
{
	if (IsTag(GameScene::Tag::PLAYER))
	{
		if (collidedWith->IsTag(GameScene::Tag::PROJECTILEENEMY))
		{
			healthPoint = healthPoint - 1;
			collidedWith->Destroy();
		}
	}
	if (IsTag(GameScene::Tag::PLAYERENEMY))
	{
		if (collidedWith->IsTag(GameScene::Tag::PROJECTILE))
		{
			healthPoint = healthPoint - 1;
			collidedWith->Destroy();
		}
	}
}

void Player::OnDestroy()
{

}

void Player::Move(Vector2f newPos)
{
	SetPosition(newPos.x, newPos.y);
}

void Player::Shoot(const Vector2f& targetPosition)
{
	float currentTime = RenderManager::Get()->GetTotalTime();

	if (currentTime - lastShootTime < shootCooldown)
	{
		return;
	}
	std::cout << currentTime << std::endl;

	lastShootTime = currentTime;

	Projectile* projectile = GetScene()->CreateEntity<Projectile>();
	projectile->OnInit(15.f, sf::Color::Red);
	projectile->SetPosition(GetPosition().x, GetPosition().y);
	projectile->SetTag(GameScene::Tag::PROJECTILE);

	// Calculer la direction vers la cible (position de la souris)
	Vector2f direction = targetPosition - GetPosition();
	direction = direction.Normalize();

	projectile->SetVelocity({ direction.x * projectile->GetSpeed(), direction.y * projectile->GetSpeed() });
}
