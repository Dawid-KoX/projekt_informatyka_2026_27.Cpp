#pragma once
#include <SFML/Graphics.hpp>

class Przeciwnik;
class Moneta;

class Gracz{
    private:
    float PosX, PosY;
    float Speed;
    float Size;
    float startX = 0.0f;
    float startY = 0.0f;
    int deaths = 0;
    int coins = 0;
    sf::RectangleShape shape;
    public:
    Gracz(float sPosX, float sPosY, float sSpeed, float sSize);
    void move(float dt);
    void clampToBounds(float width, float height);
    bool collidePrzeciwnik(const Przeciwnik& p);
    bool collideMoneta(const Moneta& p);
    bool collideMeta(const sf::FloatRect& finish) const;
    void draw(sf::RenderTarget& target) const;
    void reset();
    int getDeaths() const {return deaths;}
    int getCoins() const {return coins;}
    void resetDeaths() {deaths = 0;}
    float getPosX() const{return PosX;}
    float getPosY() const{return PosY;}
    float getSpeed() const{return Speed;}
    float getSize() const{return Size;}
    void setPosition(float x, float y);
    void setStartPosition(float x, float y);
};