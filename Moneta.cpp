#include <SFML/Graphics.hpp>
#include "Moneta.h"

Moneta::Moneta(sf::Vector2f Pos){
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition(Pos);
    shape.setFillColor(sf::Color::Yellow);
    shape.setOutlineThickness(5.f);
    shape.setOutlineColor(sf::Color::Black);
}

void Moneta::draw(sf::RenderTarget& coin) const{
    if(!collected){
        coin.draw(shape);
    }
}

bool Moneta::isCollected() const{
    return collected;
}

void Moneta::collect(){
    collected = true;
}

void Moneta::reset(){
    collected = false;
}

sf::Vector2f Moneta::getPosition() const{
    return shape.getPosition();
}

float Moneta::getRadius() const{
    return shape.getRadius();
}