#include <SFML/Graphics.hpp>
#include "Gracz.h"
#include "Przeciwnik.h"
#include <vector>

int main(){
    const float WIDTH = 1200.f;
    const float HEIGHT = 800.f;
    const float HUD_HEIGHT = 80.f;
    int death = 0;

    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Test");
    window.setFramerateLimit(120);

    Gracz gracz(600.f, 440.f, 200.f, 40.f);
    std::vector<Przeciwnik> przeciwnicy;
    przeciwnicy.emplace_back(sf::Vector2f{200.f, 200.f}, sf::Vector2f{600.f, 200.f}, true);
    przeciwnicy.emplace_back(sf::Vector2f{400.f, 400.f}, 120.f, 0.f);

    sf::RectangleShape hudBar({WIDTH, HUD_HEIGHT});
    hudBar.setPosition({0.f, 0.f});
    hudBar.setFillColor(sf::Color(128,128,128));

    sf::Clock clock;

    while(window.isOpen()){
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
        }

        float dt = clock.restart().asSeconds();
        if(dt > 0.05f){
            dt = 0.05f;
        }

        for (Przeciwnik& p : przeciwnicy) {
            p.update(dt);
        }

        gracz.move(dt);
        gracz.clampToBounds(WIDTH, HEIGHT);

        for (const Przeciwnik& p : przeciwnicy) {
            if (gracz.collidePrzeciwnik(p)) {
            death++;
            break;
        }
}

        window.clear(sf::Color::White);
        for (const Przeciwnik& p : przeciwnicy) {
            p.draw(window);
        }
        gracz.draw(window);
        window.draw(hudBar);
        window.display();
    }
    
    return 0;
}