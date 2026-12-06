#include "Przeciwnik.h"
#include <SFML/Graphics.hpp>

Przeciwnik::Przeciwnik(sf::Vector2f startPos, sf::Vector2f endPos, bool goingToEnd)
:
typRuchu(TypRuchu::Odcinek),
startPos(startPos),
endPos(endPos),
goingToEnd(goingToEnd)
{
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition(startPos);
    shape.setFillColor(sf::Color::Blue);
    shape.setOutlineThickness(5.f);
    shape.setOutlineColor(sf::Color::Black);
}

Przeciwnik::Przeciwnik(sf::Vector2f centerPos, float orbitRadius, float angle)
:
typRuchu(TypRuchu::Okrag),
centerPos(centerPos),
orbitRadius(orbitRadius),
angle(angle)
{
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    float x = centerPos.x + orbitRadius * std::cos(angle);
    float y = centerPos.y + orbitRadius * std::sin(angle);
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Blue);
    shape.setOutlineThickness(5.f);
    shape.setOutlineColor(sf::Color::Black);
}

void Przeciwnik::update(float dt){
    switch (typRuchu) {
        case TypRuchu::Odcinek: {
            sf::Vector2f target;
            if(goingToEnd == true){
                target = endPos;
            }
            else{
                target = startPos;
            }
            sf::Vector2f position = shape.getPosition();
            sf::Vector2f diff = target - position;
            float  distance = diff.length();
            float step = speed * dt;

            if(distance <= step || distance == 0.0f){
                shape.setPosition(target);
                goingToEnd = !goingToEnd;
            }
            else{
                sf::Vector2f direction = diff.normalized();
                shape.move(direction * step);
            }
            break;
        }
        case TypRuchu::Okrag: {
            if(orbitRadius > 0.0f){
                float angleSpeed = speed / orbitRadius;
                angle += angleSpeed * dt;
            }

            float x = centerPos.x + orbitRadius * std::cos(angle);
            float y = centerPos.y + orbitRadius * std::sin(angle);
            shape.setPosition({x, y});
            break;
        }
    }
}

void Przeciwnik::draw(sf::RenderTarget& target) const{
    target.draw(shape);
}

sf::Vector2f Przeciwnik::getPosition() const {
    return shape.getPosition();
}

float Przeciwnik::getRadius() const {
    return shape.getRadius();
}