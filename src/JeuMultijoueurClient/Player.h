#pragma once
#include "Entity.h"
#include "Vector2f.h"

class Player : public Entity
{
public:
	Player();
	void OnInit(float radius, const sf::Color& color) override;
	void OnUpdate() override;
	void OnCollision(Entity* collidedWith) override;
	void OnDestroy() override;

	void Move(Vector2f newPos);
	void Shoot(const Vector2f& targetPosition);

	Vector2f GetVelocity() { return velocity; }
	void SetVelocity(Vector2f newVelocity) { velocity = newVelocity; }

private:
	Vector2f velocity;

	int healthPoint;
	int mSpeedPlayer;
	float lastShootTime;
	float shootCooldown;
};

