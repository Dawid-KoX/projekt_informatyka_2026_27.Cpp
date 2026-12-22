#include "Gracz.h"
#include "Przeciwnik.h"
#include "Poziom.h"
#include "Moneta.h"
#include <SFML/Graphics.hpp>

Gracz::Gracz(float sPosX, float sPosY, float sSpeed, float sSize){
    if(sPosX > 0.f && sPosX <= 1200.f){
        PosX = sPosX;
    }
    else{
        PosX = 600.f;
    }
    if(sPosY > 80.f && sPosY <= 800.f){
        PosY = sPosY;
    }
    else{
        PosY = 440.f;
    }
    startX = PosX;
    startY = PosY;
    Speed = sSpeed;
    if(sSize >= 10.f && sSize< 720.f){
        Size = sSize;
    }
    else{
        Size = 40.f;
    }
    shape.setSize({Size, Size});
    shape.setOrigin({Size/2.f, Size/2.f});
    shape.setPosition({PosX, PosY});
    shape.setFillColor(sf::Color::Red);
    shape.setOutlineThickness(5.f);
    shape.setOutlineColor(sf::Color::Black);
}

void Gracz::move(float dt){
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Left)){
        PosX -= Speed*dt;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Right)){
        PosX += Speed*dt;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Up)){
        PosY -= Speed*dt;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Down)){
        PosY += Speed*dt;
    }
    shape.setPosition({PosX, PosY});
}

void Gracz::clampToBounds(float width, float height){
    if(PosX-Size/2.f < 0.f){
        PosX = Size/2.f;
    }
    if(PosX+Size/2.f > width){
        PosX = width-Size/2.f;
    }
    if(PosY-Size/2.f < 80.f){
        PosY = 80.f+Size/2.f;
    }
    if(PosY+Size/2.f > height){
        PosY = height-Size/2.f;
    }
    shape.setPosition({PosX, PosY});
}

bool Gracz::collidePrzeciwnik(const Przeciwnik& p){
    if((PosX + Size/2.f) >= (p.getPosition().x - p.getRadius()) && (PosX - Size/2.f) <= (p.getPosition().x + p.getRadius()) && (PosY + Size/2.f) >= (p.getPosition().y - p.getRadius()) && (PosY - Size/2.f) < (p.getPosition().y + p.getRadius())){
        deaths++;
        reset();
        shape.setPosition({PosX, PosY});
        return true;
    }
    else{
        return false;
    }
}

bool Gracz::collideMoneta(const Moneta& p){
    if(p.isCollected()){
        return false;
    }
    if((PosX + Size/2.f) >= (p.getPosition().x - p.getRadius()) && (PosX - Size/2.f) <= (p.getPosition().x + p.getRadius()) && (PosY + Size/2.f) >= (p.getPosition().y - p.getRadius()) && (PosY - Size/2.f) < (p.getPosition().y + p.getRadius())){
        return true;
    }
    else{
        return false;
    }
}

bool Gracz::collideMeta(const sf::FloatRect& finish) const{
    sf::FloatRect playerRect({PosX - Size/2.f, PosY - Size/2.f}, {Size, Size});
    return playerRect.findIntersection(finish).has_value();
}

void Gracz::draw(sf::RenderTarget& target) const{
    target.draw(shape);
}

void Gracz::reset(){
    PosX = startX;
    PosY = startY;
    shape.setPosition({PosX, PosY});
}

void Gracz::setPosition(float x, float y){
    PosX = x;
    PosY = y;
    shape.setPosition({PosX, PosY});
}

void Gracz::setStartPosition(float x, float y){
    startX = x;
    startY = y;
    PosX = x;
    PosY = y;
    shape.setPosition({PosX, PosY});
}