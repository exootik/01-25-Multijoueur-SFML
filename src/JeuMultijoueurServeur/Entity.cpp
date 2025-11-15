#include "pch.h"
#include "Entity.h"
#include "ServerApp.h"

Entity::Entity()
{

}
void Entity::Init(float radius, Vector2f position)
{
	mPosition = position;
	mDirection = Vector2f(0.0f, 0.0f);
	mSpeed = 0.0f;
	mToDestroy = false;
	mTag = -1;
	mRadius = radius;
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

	float radius1 = mRadius;
	float radius2 = other->mRadius;

	float sqrRadius = (radius1 + radius2) * (radius1 + radius2);

	return sqrLength < sqrRadius;
}

Vector2f Entity::GetPosition(float ratioX, float ratioY) const
{
	/*float size = mRadius * 2;
	Vector2f position = mPosition;

	position.x += size * ratioX;
	position.y += size * ratioY;

	return position;*/
	return mPosition;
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

float Entity::GetTotalTime() const
{
	return ServerApp::Get()->GetTotalTime();
}

float Entity::GetElapsedTime() const
{
	return ServerApp::Get()->GetElapsedTime();
}