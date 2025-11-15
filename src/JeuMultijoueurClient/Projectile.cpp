#include "pch.h"
#include "Projectile.h"
#include "Entity.h"
#include "GameScene.h"

Projectile::Projectile()
{

}

void Projectile::OnInit(float radius, const sf::Color& color)
{
	Init(radius, color);
	mSpeedProjectile = 750.0f;
	SetTag(GameScene::Tag::PROJECTILE);
}

void Projectile::OnUpdate()
{
	Move();
}

void Projectile::OnCollision(Entity* collideWith)
{
	if (collideWith->IsTag(GameScene::Tag::OBSTACLE))
	{
		Destroy();
	}
}

void Projectile::OnDestroy()
{

}

void Projectile::Move()
{
	// Calcul du déplacement
	Vector2f movement = velocity * GetElapsedTime(); // Déplacement = direction * vitesse * delta time
	SetPosition(GetPosition().x + movement.x, GetPosition().y + movement.y);
}