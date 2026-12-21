#pragma once
#include <SFML/Graphics.hpp>

class Moneta{
    private:
    float radius = 10.f;
    sf::CircleShape shape;
    sf::Vector2f Pos;
    bool collected = false;
    public:
    Moneta(sf::Vector2f Pos);
    void draw(sf::RenderTarget& coin) const;
    bool isCollected() const;
    void collect();
    void reset();
    sf::Vector2f getPosition() const;
    float getRadius() const;
};