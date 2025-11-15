#include "pch.h"
#include "Entity.h"
#include "RenderManager.h"

Entity::Entity()
{

}
void Entity::Init(float radius, const sf::Color& color)
{
	mDirection = Vector2f(0.0f, 0.0f);
	mSpeed = 0.0f;
	mToDestroy = false;
	mTag = -1;

	mShape.setRadius(radius);
	mShape.setFillColor(color);
	mShape.setOrigin({ 0.f, 0.f });
}

void Entity::Destroy()
{
	mToDestroy = true;
	OnDestroy();
}

bool Entity::IsColliding(Entity* other) const
{
	Vector2f distance = GetPosition(0.5f, 0.5f) - other->GetPosition(0.5f, 0.5f);

	float sqrLength = (distance.x * distance.x) + (distance.y * distance.y);

	float radius1 = mShape.getRadius();
	float radius2 = other->mShape.getRadius();

	float sqrRadius = (radius1 + radius2) * (radius1 + radius2);

	return sqrLength < sqrRadius;
}

void Entity::SetPosition(float x, float y, float ratioX, float ratioY)
{
	float size = mShape.getRadius() * 2;

	x -= size * ratioX;
	y -= size * ratioY;

	mShape.setPosition({ x, y });
}

Vector2f Entity::GetPosition(float ratioX, float ratioY) const
{
	float size = mShape.getRadius() * 2;
	Vector2f position(mShape.getPosition().x, mShape.getPosition().y);
	position.x += size * ratioX;
	position.y += size * ratioY;

	return position;
}

bool Entity::GoToDirection(int x, int y, float speed)
{
	std::cout << "GoToDirection" << std::endl;
	if (speed > 0)
		mSpeed = speed;

	Vector2f position = GetPosition(0.5f, 0.5f);
	Vector2f direction = Vector2f(x - position.x, y - position.y);

	bool success = Normalize(direction);
	if (success == false)
		return false;

	mDirection = direction;

	return true;
}


void Entity::SetDirection(float x, float y, float speed)
{
	if (speed > 0)
		mSpeed = speed;

	mDirection = Vector2f(x, y);
}

void Entity::MoveClient(Vector2f newPos)
{
	SetPosition(newPos.x, newPos.y);
}

bool Entity::Normalize(Vector2f& vector)
{
	float magnitude = std::sqrt(vector.x * vector.x + vector.y * vector.y);

	if (magnitude != 0)
	{
		vector.x /= magnitude;
		vector.y /= magnitude;

		return true;
	}

	return false;
}

SceneManager* Entity::GetScene() const
{
	return RenderManager::Get()->GetScene();
}

float Entity::GetTotalTime() const
{
	return RenderManager::Get()->GetTotalTime();
}

float Entity::GetElapsedTime() const
{
	return RenderManager::Get()->GetElapsedTime();
}