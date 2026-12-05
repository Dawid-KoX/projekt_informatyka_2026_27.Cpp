#include <SFML/Graphics.hpp>
#include "Gracz.h"

int main(){
    const float WIDTH = 1200.f;
    const float HEIGHT = 800.f;
    const float HUD_HEIGHT = 80.f;

    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Test");
    window.setFramerateLimit(120);

    Gracz gracz(600.f, 440.f, 200.f, 40.f);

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

        gracz.move(dt);
        gracz.clampToBounds(WIDTH, HEIGHT);

        window.clear(sf::Color::White);
        gracz.draw(window);
        window.draw(hudBar);
        window.display();
    }
    
    return 0;
}