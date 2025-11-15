#include "pch.h"
#include "Vector2f.h"

// Constructeurs
Vector2f::Vector2f() : x(0), y(0) {}

Vector2f::Vector2f(float x, float y) : x(x), y(y) {}

// Opérateurs
Vector2f Vector2f::operator+(const Vector2f& other) const
{
    return Vector2f(x + other.x, y + other.y);
}

Vector2f Vector2f::operator-(const Vector2f& other) const
{
    return Vector2f(x - other.x, y - other.y);
}

Vector2f Vector2f::operator*(float scalar) const
{
    return Vector2f(x * scalar, y * scalar);
}

Vector2f Vector2f::operator/(float scalar) const
{
    return Vector2f(x / scalar, y / scalar);
}

Vector2f Vector2f::operator*(int scalar) const
{
    return Vector2f(x * scalar, y * scalar);
}

// Méthodes utilitaires
float Vector2f::Magnitude() const
{
    return std::sqrt(x * x + y * y);
}

Vector2f Vector2f::Normalize() const
{
    float mag = Magnitude();
    return mag != 0 ? Vector2f(x / mag, y / mag) : Vector2f(0, 0);
}

void Vector2f::Set(float newX, float newY)
{
    x = newX;
    y = newY;
}