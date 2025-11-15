#pragma once
#include "Entity.h"
#include "Vector2f.h"

class Player : public Entity
{
public:
	Player();
	void OnInit(float radius, Vector2f position) override;
	void OnUpdate() override;
	void OnCollision(Entity* collidedWith) override;
	void OnDestroy() override;

	void Move(int mInput);
	void Shoot(const Vector2f& playerPos, const Vector2f& targetPos);

	Vector2f GetVelocity() { return velocity; }
	void SetVelocity(Vector2f newVelocity) { velocity = newVelocity; }

	int GetId() const { return playerId; }
	void SetId(int id) { playerId = id; }

private:
	Vector2f velocity;

	int playerId;
	int healthPoint;
	int mSpeedPlayer;
	float lastShootTime;
	float shootCooldown;

};

