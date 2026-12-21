#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Przeciwnik.h"
#include "Moneta.h"

class Gracz;

class Poziom {
private:
    sf::Vector2f PlayerStart;
    sf::FloatRect finish;
    sf::RectangleShape finishShape;
    std::vector<sf::RectangleShape> walls;
    std::vector<Przeciwnik> obstacles;
    std::vector<Moneta> coins;

public:
    Poziom(sf::Vector2f start, sf::FloatRect metaRect);

    void addObstacle(const Przeciwnik& obstacle);
    void addCoin(const Moneta& coin);
    void addWall(sf::Vector2f pos, sf::Vector2f size, sf::Color colour = sf::Color(200, 200, 220));

    void update(float dt);
    void draw(sf::RenderWindow& window) const;

    bool ifPlayerFin(const Gracz& gracz) const;
    bool checkCollision(Gracz& gracz);
    void resolveWallCollision(Gracz& gracz);
    bool allCoinsCollected() const;
    void resetCoins();

    sf::Vector2f getPlayerStart() const;
    const std::vector<Przeciwnik>& getObstacles() const;
    std::vector<Moneta>& getCoins();
    const std::vector<Moneta>& getCoins() const;

    Poziom() = default;
    bool loadFromFile(const std::string& path);
};