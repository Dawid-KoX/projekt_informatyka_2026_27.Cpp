#pragma once
#include <SFML/Graphics.hpp>

class Przeciwnik;

class Gracz{
    private:
    float PosX, PosY;
    float Speed;
    float Size;
    float startX = 0.0f;
    float startY = 0.0f;
    sf::RectangleShape shape;
    public:
    Gracz(float sPosX, float sPosY, float sSpeed, float sSize);
    void move(float dt);
    void clampToBounds(float width, float height);
    bool collidePrzeciwnik(const Przeciwnik& p);
    //bool collideMoneta(const Moneta& p);
    //bool collideMeta(const Meta& p);
    void draw(sf::RenderTarget& target) const;
    void reset();
    float getPosX() const{return PosX;}
    float getPosY() const{return PosY;}
    float getSpeed() const{return Speed;}
    float getSize() const{return Size;}
};