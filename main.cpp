#include <SFML/Graphics.hpp>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "Gracz.h"
#include "Przeciwnik.h"
#include "Poziom.h"

namespace {
bool loadAnyFont(sf::Font& font){
    const char* candidates[] = {
        "arial.ttf",
        "font.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/Arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/calibri.ttf",
        "C:/Windows/Fonts/tahoma.ttf",
        "C:/Windows/Fonts/consola.ttf"
    };

    for(const char* path : candidates){
        if(font.openFromFile(path)){
            std::cerr << "Zaladowano czcionke: " << path << "\n" << std::flush;
            return true;
        }
    }
    return false;
}
} // namespace

int main(){
    const float WIDTH = 1200.f;
    const float HEIGHT = 800.f;
    const float HUD_HEIGHT = 80.f;

    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "Test");
    window.setFramerateLimit(120);

    const std::vector<std::string> levelFiles = {
        "poziomy/poziom1.txt",
        "poziomy/poziom2.txt",
        "poziomy/poziom3.txt"
    };
    std::size_t currentLevel = 0;

    Poziom poziom;
    if(!poziom.loadFromFile(levelFiles[currentLevel])){
        std::cerr << "Nie udalo sie wczytac poziomu: " << levelFiles[currentLevel] << "\n" << std::flush;
        return 1;
    }

    Gracz gracz(poziom.getStartGracza().x, poziom.getStartGracza().y, 200.f, 40.f);

    sf::RectangleShape hudBar({WIDTH, HUD_HEIGHT});
    hudBar.setPosition({0.f, 0.f});
    hudBar.setFillColor(sf::Color(128, 128, 128));

    sf::Font font;
    const bool fontLoaded = loadAnyFont(font);

    std::optional<sf::Text> deathText;
    std::optional<sf::Text> levelText;
    if(fontLoaded){
        deathText.emplace(font, "Zgony: 0", 24);
        deathText->setFillColor(sf::Color::White);
        deathText->setPosition({20.f, 20.f});

        levelText.emplace(font, "Poziom: 1 / " + std::to_string(levelFiles.size()), 24);
        levelText->setFillColor(sf::Color::White);
        levelText->setPosition({220.f, 20.f});
    }
    else{
        std::cerr << "Brak czcionki, licznik nie bedzie rysowany.\n" << std::flush;
    }

    sf::Clock clock;

    while(window.isOpen()){
        while(const std::optional event = window.pollEvent()){
            if(event->is<sf::Event::Closed>()){
                window.close();
            }
        }

        float dt = clock.restart().asSeconds();
        if(dt > 0.05f){
            dt = 0.05f;
        }

        gracz.move(dt);
        gracz.clampToBounds(WIDTH, HEIGHT);
        poziom.resolveWallCollision(gracz);
        poziom.update(dt);

        if(poziom.checkCollision(gracz)){
            gracz.reset();
        }

        if(poziom.ifPlayerFin(gracz)){
            currentLevel = (currentLevel + 1) % levelFiles.size();
            if(poziom.loadFromFile(levelFiles[currentLevel])){
                gracz.setStartPosition(poziom.getStartGracza().x, poziom.getStartGracza().y);
                if(levelText){
                    levelText->setString("Poziom: " + std::to_string(currentLevel + 1) + "/" + std::to_string(levelFiles.size()));
                }
            } 
            else{
                std::cerr << "Nie udalo sie wczytac poziomu: " << levelFiles[currentLevel] << "\n" << std::flush;
            }
        }

        
        if(deathText){
            deathText->setString("Zgony: " + std::to_string(gracz.getDeaths()));
        }


        window.clear(sf::Color::White);
        poziom.draw(window);
        gracz.draw(window);
        window.draw(hudBar);
        if(deathText){
            window.draw(*deathText);
        }
        if(levelText){
            window.draw(*levelText);
        }
        window.display();
    }

    return 0;
}