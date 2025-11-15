#pragma once

class Vector2f
{
public:
    float x;
    float y;

    // Constructeurs
    Vector2f();
    Vector2f(float x, float y);

    // Méthodes
    Vector2f operator+(const Vector2f& other) const;
    Vector2f operator-(const Vector2f& other) const;
    Vector2f operator*(float scalar) const;
    Vector2f operator/(float scalar) const;
    Vector2f operator*(int scalar) const;

    float Magnitude() const;       // Longueur du vecteur
    Vector2f Normalize() const;   // Retourne un vecteur normalisé

    // Méthode pour définir les coordonnées
    void Set(float newX, float newY);
};
