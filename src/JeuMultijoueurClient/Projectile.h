#pragma once
#include "Entity.h"
#include "Vector2f.h"

class Projectile : public Entity
{
public:
	Projectile();
	void OnInit(float radius, const sf::Color& color) override;
	void OnUpdate() override;
	void OnCollision(Entity* collideWith) override;
	void OnDestroy() override;

	void Move();

	Vector2f GetVelocity() { return velocity; }
	void SetVelocity(Vector2f newVelocity) { velocity = newVelocity; }
	float GetSpeed() { return mSpeedProjectile; }
	void SetSpeed(float newSpeed) { mSpeedProjectile = newSpeed; }
private:
	Vector2f velocity;
	float mSpeedProjectile;
};

