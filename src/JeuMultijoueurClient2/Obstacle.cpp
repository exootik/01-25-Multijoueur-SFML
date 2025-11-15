#include "pch.h"
#include "Obstacle.h"
#include "GameScene.h"

Obstacle::Obstacle()
{

}
void Obstacle::OnInit(float radius, const sf::Color& color)
{
	Init(radius, color);
	SetTag(GameScene::Tag::OBSTACLE);
}

void Obstacle::OnCollision(Entity* collideWith)
{

}