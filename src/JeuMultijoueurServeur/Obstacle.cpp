#include "pch.h"
#include "Obstacle.h"
#include "GameManager.h"

Obstacle::Obstacle()
{

}
void Obstacle::OnInit(float radius, Vector2f position)
{
	Init(radius, position);
	SetTag(GameManager::Tag::OBSTACLE);
}

void Obstacle::OnCollision(Entity* collideWith)
{

}