#pragma once

#include "Vector2f.h"

namespace sf
{
    class Shape;
    class Color;
}

class SceneManager;

class Entity
{
    /* struct Target
     {
         sf::Vector2i position;
         float distance;
         bool isSet;
     };*/

protected:
    sf::CircleShape mShape;
    Vector2f mDirection;
    //Target mTarget;
    float mSpeed;
    bool mToDestroy;
    int mTag;

public:
    void Init(float radius, const sf::Color& color);

    bool GoToDirection(int x, int y, float speed = -1.f);
    void SetPosition(float x, float y, float ratioX = 0.5f, float ratioY = 0.5f);
    void SetDirection(float x, float y, float speed = -1.f);
    void SetSpeed(float speed) { mSpeed = speed; }
    void SetTag(int tag) { mTag = tag; }
    // float GetSpeed() { return mSpeed; }
    float GetRadius() const { return mShape.getRadius(); }

    Vector2f GetPosition(float ratioX = 0.5f, float ratioY = 0.5f) const;
    sf::Shape* GetShape() { return &mShape; }

    void MoveClient(Vector2f newPos);

    bool IsTag(int tag) const { return mTag == tag; }
    bool IsColliding(Entity* other) const;

    void Destroy();
    bool ToDestroy() const { return mToDestroy; }

    template<typename T>
    T* GetScene() const;

    SceneManager* GetScene() const;
    float GetTotalTime() const;
    float GetElapsedTime() const;

    template<typename T>
    T* CreateEntity();

    virtual ~Entity() = default;
    Entity();

    virtual void OnInit(float radius, const sf::Color& color) {};
    virtual void OnUpdate() {};
    virtual void OnCollision(Entity* collidedWith) {};
    virtual void OnDestroy() {};

    bool Normalize(Vector2f& vector);

private:
    friend class RenderManager;
};
#include "Entity.inl";

