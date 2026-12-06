#pragma once
#include <SFML/Graphics.hpp>

enum class TypRuchu {
    Odcinek,
    Okrag
};

class Przeciwnik{
    private:
    TypRuchu typRuchu = TypRuchu::Odcinek;
    float radius = 20.f;
    const float speed = 200.f;
    sf::CircleShape shape;

    sf::Vector2f startPos;
    sf::Vector2f endPos;
    bool goingToEnd = true;

    sf::Vector2f centerPos;
    float orbitRadius = 0.0f;
    float angle = 0.0f;
    
    public:
    Przeciwnik(sf::Vector2f startPos, sf::Vector2f endPos, bool goingToEnd = true);
    Przeciwnik(sf::Vector2f centerPos, float orbitRadius, float angle);
    void update(float dt);
    void draw(sf::RenderTarget& target) const;
    sf::Vector2f getPosition() const;
    float getRadius() const;
};