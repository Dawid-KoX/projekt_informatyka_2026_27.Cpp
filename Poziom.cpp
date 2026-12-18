#include "Poziom.h"
#include "Gracz.h"

Poziom::Poziom(sf::Vector2f start, sf::FloatRect metaRect)
    :PlayerStart(start), finish(metaRect){
    finishShape.setPosition(finish.position);
    finishShape.setSize(finish.size);
    finishShape.setFillColor(sf::Color(80, 200, 120, 180));
}

void Poziom::addObstacle(const Przeciwnik& przeciwnik) {
    obstacles.push_back(przeciwnik);
}

void Poziom::addWall(sf::Vector2f pos, sf::Vector2f size, sf::Color colour) {
    sf::RectangleShape wall;
    wall.setPosition(pos);
    wall.setSize(size);
    wall.setFillColor(colour);
    walls.push_back(wall);
}

void Poziom::update(float dt) {
    for (auto& obstacle : obstacles) {
        obstacle.update(dt);
    }
}

void Poziom::draw(sf::RenderWindow& window) const {
    window.draw(finishShape);

    for (const auto& wall : walls) {
        window.draw(wall);
    }

    for (const auto& obstacle : obstacles) {
        obstacle.draw(window);
    }
}

bool Poziom::ifPlayerFin(const Gracz& gracz) const {
    return gracz.collideMeta(finish);
}

bool Poziom::checkCollision(Gracz& gracz) {
    for (const auto& obstacle : obstacles) {
        if (gracz.collidePrzeciwnik(obstacle)) {
            return true;
        }
    }
    return false;
}

void Poziom::resolveWallCollision(Gracz& gracz) {
    float half = gracz.getSize() / 2.f;

    for (const auto& wall : walls) {
        float gLeft   = gracz.getPosX() - half;
        float gRight  = gracz.getPosX() + half;
        float gTop    = gracz.getPosY() - half;
        float gBottom = gracz.getPosY() + half;

        sf::Vector2f wPos  = wall.getPosition();
        sf::Vector2f wSize = wall.getSize();
        float wLeft   = wPos.x;
        float wRight  = wPos.x + wSize.x;
        float wTop    = wPos.y;
        float wBottom = wPos.y + wSize.y;

        bool overlap = (gRight > wLeft && gLeft < wRight && gBottom > wTop && gTop < wBottom);
        if (!overlap) continue;

        float fromLeft   = gRight - wLeft;
        float fromRight  = wRight - gLeft;
        float fromTop    = gBottom - wTop;
        float fromBottom = wBottom - gTop;

        float minX = std::min(fromLeft, fromRight);
        float minY = std::min(fromTop, fromBottom);

        if (minX < minY) {
            if(fromLeft < fromRight){
                gracz.setPosition(wLeft - half, gracz.getPosY());
            }
            else{
                gracz.setPosition(wRight + half, gracz.getPosY());
            }
        } 
        else {
            if(fromTop < fromBottom){
                gracz.setPosition(gracz.getPosX(), wTop - half);
            }
            else{
                gracz.setPosition(gracz.getPosX(), wBottom + half);
            }
        }
    }
}

sf::Vector2f Poziom::getStartGracza() const {
    return PlayerStart;
}

const std::vector<Przeciwnik>& Poziom::getPrzeszkody() const {
    return obstacles;
}