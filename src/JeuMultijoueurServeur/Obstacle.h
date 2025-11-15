#pragma once
#include "Entity.h"
#include "vector2f.h"
#include "ServerUDP.h"

class Obstacle : public Entity
{
public:
	Obstacle();
	void OnInit(float radius, Vector2f position) override;
	void OnCollision(Entity* collideWith) override;
};

