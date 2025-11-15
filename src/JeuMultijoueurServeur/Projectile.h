#pragma once
#include "Entity.h"
#include "Vector2f.h"

class Projectile : public Entity
{
public:
	Projectile();
	void OnInit(float radius, Vector2f position) override;
	void OnUpdate() override;
	void OnCollision(Entity* collideWith) override;
	void OnDestroy() override;

	void InitVelocity(Vector2f posPlayer, Vector2f posTarget);
	void Move();

	Vector2f GetVelocity() { return velocity; }
	void SetVelocity(Vector2f newVelocity) { velocity = newVelocity; }
	float GetSpeed() { return mSpeedProjectile; }
	void SetSpeed(float newSpeed) { mSpeedProjectile = newSpeed; }
private:
	Vector2f velocity;
	float mSpeedProjectile;
	float lastShootTime;
	float shootCooldown;
};

