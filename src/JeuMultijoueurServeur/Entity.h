#pragma once

#include "Vector2f.h"
// #include "ServerUDP.h"

class Entity
{

protected:
    Vector2f mPosition;
    Vector2f mDirection;
    float mSpeed;
    bool mToDestroy;
    int mTag;
    float mRadius;

public:
    void Init(float radius, Vector2f position);

    void SetSpeed(float speed) { mSpeed = speed; }
    void SetTag(int tag) { mTag = tag; }
    void SetPosition(const Vector2f& position) { mPosition = position; }

    Vector2f GetPosition(float ratioX = 0.5f, float ratioY = 0.5f) const;

    bool IsTag(int tag) const { return mTag == tag; }
    bool IsColliding(Entity* other) const;

    void Destroy();
    bool ToDestroy() const { return mToDestroy; }

    float GetTotalTime() const;
    float GetElapsedTime() const;

    virtual ~Entity() = default;
    Entity();

    virtual void OnInit(float radius, Vector2f position) {};
    virtual void OnUpdate() {};
    virtual void OnCollision(Entity* collidedWith) {};
    virtual void OnDestroy() {};

    bool Normalize(Vector2f& vector);
};

