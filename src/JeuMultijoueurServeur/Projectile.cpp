#include "pch.h"
#include "Projectile.h"
#include "Entity.h"
#include "GameManager.h"
#include "ServerApp.h"

Projectile::Projectile()
{

}

void Projectile::OnInit(float radius, Vector2f position)
{
	Init(radius, position);
	mSpeedProjectile = 750.0f;
	lastShootTime = 0.0f;
	shootCooldown = 1.0f;
	SetTag(GameManager::Tag::PROJECTILE);
}

void Projectile::OnUpdate()
{
	// std::cout << "OnUpdate projectile " << std::endl;
	// Move();
}

void Projectile::OnCollision(Entity* collideWith)
{
	if (collideWith->IsTag(GameManager::Tag::OBSTACLE))
	{
		Destroy();
	}
}

void Projectile::OnDestroy()
{

}

void Projectile::InitVelocity(Vector2f posPlayer, Vector2f posTarget)
{
	float currentTime = ServerApp::Get()->GetTotalTime();

	if (currentTime - lastShootTime < shootCooldown)
	{
		return;
	}
	std::cout << currentTime << std::endl;

	lastShootTime = currentTime;

	Vector2f direction = posTarget - posPlayer;
	direction = direction.Normalize();

	SetVelocity({ direction.x * GetSpeed(), direction.y * GetSpeed() });
}

void Projectile::Move()
{
	Vector2f movement = velocity * GetElapsedTime(); // Déplacement = direction * vitesse * delta time
	SetPosition(Vector2f{ GetPosition().x + movement.x, GetPosition().y + movement.y });
	// std::cout << "Move du projectile :  " << GetPosition().x << "  " << GetPosition().y << std::endl;
}