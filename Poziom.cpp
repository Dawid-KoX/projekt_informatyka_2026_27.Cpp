#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include "Poziom.h"
#include "Gracz.h"

Poziom::Poziom(sf::Vector2f start, sf::FloatRect metaRect)
    :PlayerStart(start), finish(metaRect){
    finishShape.setPosition(finish.position);
    finishShape.setSize(finish.size);
    finishShape.setFillColor(sf::Color(80, 200, 120, 180));
}

void Poziom::addObstacle(const Przeciwnik& obstacle){
    obstacles.push_back(obstacle);
}

void Poziom::addCoin(const Moneta& coin){
    coins.push_back(coin);
}

void Poziom::addWall(sf::Vector2f pos, sf::Vector2f size, sf::Color colour){
    sf::RectangleShape wall;
    wall.setPosition(pos);
    wall.setSize(size);
    wall.setFillColor(colour);
    walls.push_back(wall);
}

void Poziom::update(float dt){
    for(auto& obstacle : obstacles){
        obstacle.update(dt);
    }

    if(allCoinsCollected()){
        finishShape.setFillColor(sf::Color(80, 200, 120, 180));
    }  
    else{
        finishShape.setFillColor(sf::Color(200, 80, 80, 120));
    }
}

void Poziom::draw(sf::RenderWindow& window) const{
    window.draw(finishShape);

    for(const auto& wall : walls){
        window.draw(wall);
    }

    for(const auto& obstacle : obstacles){
        obstacle.draw(window);
    }

    for(const auto& coin : coins){
        coin.draw(window);
    }
}

bool Poziom::ifPlayerFin(const Gracz& gracz) const{
    return gracz.collideMeta(finish);
}

bool Poziom::checkCollision(Gracz& gracz){
    for(const auto& obstacle : obstacles){
        if(gracz.collidePrzeciwnik(obstacle)){
            return true;
        }
    }
    return false;
}

void Poziom::resolveWallCollision(Gracz& gracz){
    float half = gracz.getSize()/2.f;

    for(const auto& wall : walls){
        float gLeft = gracz.getPosX() - half;
        float gRight = gracz.getPosX() + half;
        float gTop = gracz.getPosY() - half;
        float gBottom = gracz.getPosY() + half;

        sf::Vector2f wPos  = wall.getPosition();
        sf::Vector2f wSize = wall.getSize();
        float wLeft = wPos.x;
        float wRight = wPos.x + wSize.x;
        float wTop = wPos.y;
        float wBottom = wPos.y + wSize.y;

        bool overlap = (gRight > wLeft && gLeft < wRight && gBottom > wTop && gTop < wBottom);
        if(!overlap){
            continue;
        }

        float fromLeft = gRight - wLeft;
        float fromRight = wRight - gLeft;
        float fromTop = gBottom - wTop;
        float fromBottom = wBottom - gTop;

        float minX = std::min(fromLeft, fromRight);
        float minY = std::min(fromTop, fromBottom);

        if(minX < minY){
            if(fromLeft < fromRight){
                gracz.setPosition(wLeft - half, gracz.getPosY());
            }
            else{
                gracz.setPosition(wRight + half, gracz.getPosY());
            }
        } 
        else{
            if(fromTop < fromBottom){
                gracz.setPosition(gracz.getPosX(), wTop - half);
            }
            else{
                gracz.setPosition(gracz.getPosX(), wBottom + half);
            }
        }
    }
}

bool Poziom::allCoinsCollected() const{
    for(const auto& coin : coins){
        if(!coin.isCollected()){
            return false;
        }
    }
    return true;
}

void Poziom::resetCoins(){
    for(auto& coin : coins){
        coin.reset();
    }
}

sf::Vector2f Poziom::getPlayerStart() const{
    return PlayerStart;
}

const std::vector<Przeciwnik>& Poziom::getObstacles() const{
    return obstacles;
}

std::vector<Moneta>& Poziom::getCoins(){
    return coins;
}

const std::vector<Moneta>& Poziom::getCoins() const{
    return coins;
}

bool Poziom::loadFromFile(const std::string& path){
    std::ifstream file(path);
    if(!file.is_open()){
        return false;
    }

    walls.clear();
    obstacles.clear();
    coins.clear();
    PlayerStart = {120.f, 440.f};
    finish = sf::FloatRect({1050.f, 150.f}, {80.f, 550.f});

    std::string line;
    while(std::getline(file, line)){
        if(line.empty() || line[0] == '#'){
            continue;
        }

        std::istringstream iss(line);
        std::string type;
        iss >> type;

        if(type == "START"){
            iss >> PlayerStart.x >> PlayerStart.y;
        }
        else if(type == "META"){
            float x, y, w, h;
            iss >> x >> y >> w >> h;
            finish = sf::FloatRect({x, y}, {w, h});
        }
        else if(type == "WALL"){
            float x, y, w, h;
            iss >> x >> y >> w >> h;
            addWall({x, y}, {w, h});
        }
        else if(type == "LINE"){
            float x1, y1, x2, y2;
            int going = 1;
            iss >> x1 >> y1 >> x2 >> y2 >> going;
            addObstacle(Przeciwnik({x1, y1}, {x2, y2}, going != 0));
        }
        else if(type == "CIRCLE"){
            float cx, cy, radius, angle;
            iss >> cx >> cy >> radius >> angle;
            addObstacle(Przeciwnik({cx, cy}, radius, angle));
        }
        else if(type == "COIN"){
            float x, y;
            iss >> x >> y;
            addCoin(Moneta({x, y}));
        }
    }

    finishShape.setPosition(finish.position);
    finishShape.setSize(finish.size);
    finishShape.setFillColor(sf::Color(80, 200, 120, 180));
    return true;
}