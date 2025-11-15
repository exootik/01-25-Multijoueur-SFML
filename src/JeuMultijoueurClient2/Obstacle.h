#pragma once
#include "Entity.h"
#include "vector2f.h"

class Obstacle : public Entity
{
public:
	Obstacle();
	void OnInit(float radius, const sf::Color& color) override;
	void OnCollision(Entity* collideWith) override;
};

