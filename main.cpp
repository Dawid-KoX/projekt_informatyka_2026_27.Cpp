#include <SFML/Graphics.hpp>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include <algorithm>
#include "Gracz.h"
#include "Przeciwnik.h"
#include "Poziom.h"
#include "MenuWHG.h"
#include "Wyniki.h"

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
    bool inMenu = true;
    bool isPaused = false;
    bool inScores = false;
    std::vector<RunRecord> scores;
    bool runSaved = false;
    int totalRunDeaths = 0;
    

    sf::RectangleShape pauseOverlay({WIDTH, HEIGHT});
    pauseOverlay.setPosition({0.f, 0.f});
    pauseOverlay.setFillColor(sf::Color(0, 0, 0, 150));

    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "World's Hardest Game Copy");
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

    Gracz gracz(poziom.getPlayerStart().x, poziom.getPlayerStart().y, 200.f, 40.f);
    int deathsBeforeLevel = gracz.getDeaths();

    sf::RectangleShape hudBar({WIDTH, HUD_HEIGHT});
    hudBar.setPosition({0.f, 0.f});
    hudBar.setFillColor(sf::Color(128, 128, 128));

    sf::Font font;
    const bool fontLoaded = loadAnyFont(font);

    std::optional<sf::Text> deathText;
    std::optional<sf::Text> levelText;
    std::optional<sf::Text> coinText;
    std::optional<Menu> menu;
    if(fontLoaded){
        deathText.emplace(font, "Zgony: 0", 24);
        deathText->setFillColor(sf::Color::White);
        deathText->setPosition({20.f, 20.f});

        levelText.emplace(font, "Poziom: 1 / " + std::to_string(levelFiles.size()), 24);
        levelText->setFillColor(sf::Color::White);
        levelText->setPosition({220.f, 20.f});

        coinText.emplace(font, "Monety: 0 / ", 24);
        coinText->setFillColor(sf::Color::White);
        coinText->setPosition({420.f, 20.f});

        menu.emplace(static_cast<float>(WIDTH), static_cast<float>(HEIGHT), font);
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

            if(const auto* key = event->getIf<sf::Event::KeyPressed>()){
                if(inScores){
                    if(key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::Enter){
                        inScores = false;
                        inMenu = !isPaused;
                    }
                }
                else if(inMenu && menu.has_value()){
                    if(key->code == sf::Keyboard::Key::Up){
                        menu->przesunG();
                    }
                    else if(key->code == sf::Keyboard::Key::Down){
                        menu->przesunD();
                    }
                    else if(key->code == sf::Keyboard::Key::Enter){
                        const int selected = menu->getSelectedItem();
                        if(selected == 0){
                            menu->setPaused(false);
                            inMenu = false;
                            isPaused = false;
                            clock.restart();
                        }
                        else if(selected == 1){
                            scores = loadAndSortScores("wyniki.txt");
                            inScores = true;
                        }
                        else if(selected == 2){
                            window.close();
                        }
                    }
                }
                else if(isPaused && menu.has_value()){
                    if(key->code == sf::Keyboard::Key::Escape){
                        menu->setPaused(false);
                        isPaused = false;
                        clock.restart();
                    }
                    else if(key->code == sf::Keyboard::Key::Up){
                        menu->przesunG();
                    }
                    else if(key->code == sf::Keyboard::Key::Down){
                        menu->przesunD();
                    }
                    else if(key->code == sf::Keyboard::Key::Enter){
                        const int selected = menu->getSelectedItem();
                        if(selected == 0){
                            menu->setPaused(false);
                            isPaused = false;
                            clock.restart();
                        }
                        else if(selected == 1){
                            scores = loadAndSortScores("wyniki.txt");
                            inScores = true;
                        }
                        else if(selected == 2){
                            window.close();
                        }
                    }
                }
                else if(key->code == sf::Keyboard::Key::Escape && menu.has_value()){
                    menu->setPaused(true);
                    isPaused = true;
                }
            }
        }

        float dt = clock.restart().asSeconds();
        if(dt > 0.05f){
            dt = 0.05f;
        }

        if(!inMenu && !isPaused && !inScores){
            gracz.move(dt);
            gracz.clampToBounds(WIDTH, HEIGHT);
            poziom.resolveWallCollision(gracz);
            poziom.update(dt);

            if(poziom.checkCollision(gracz)){
                poziom.resetCoins();
                gracz.reset();
            }

            for (auto& coin : poziom.getCoins()) {
                if (gracz.collideMoneta(coin)) {
                    coin.collect();
                }
            }

            if(poziom.ifPlayerFin(gracz) && poziom.allCoinsCollected()){
                const int levelDeaths = gracz.getDeaths() - deathsBeforeLevel;
                totalRunDeaths += (levelDeaths > 0 ? levelDeaths : 0);

                const bool finishedAllLevels = (currentLevel + 1 == levelFiles.size());
                if(finishedAllLevels && !runSaved){
                    saveScore("wyniki.txt", totalRunDeaths);
                    runSaved = true;
                }
                currentLevel = (currentLevel + 1) % levelFiles.size();
                if(currentLevel == 0){
                    totalRunDeaths = 0;
                    runSaved = false;
                    gracz.resetDeaths();

                    isPaused = false;
                    inScores = false;
                    inMenu = true;
                    if (menu.has_value()) {
                        menu->setPaused(false);
                    }
                }
                if(poziom.loadFromFile(levelFiles[currentLevel])){
                    gracz.setStartPosition(poziom.getPlayerStart().x, poziom.getPlayerStart().y);
                    deathsBeforeLevel = gracz.getDeaths();
                    if(levelText){
                        levelText->setString("Poziom: " + std::to_string(currentLevel + 1) + "/" + std::to_string(levelFiles.size()));
                    }
                } 
                else{
                    std::cerr << "Nie udalo sie wczytac poziomu: " << levelFiles[currentLevel] << "\n" << std::flush;
                }
            }
        }

        
        if(deathText){
            deathText->setString("Zgony: " + std::to_string(gracz.getDeaths()));
        }

        std::size_t collectedCount = 0;
        for(const auto& coin : poziom.getCoins()){
            if(coin.isCollected()){
                ++collectedCount;
            }
        }

        if(coinText){
            coinText->setString("Monety: " + std::to_string(collectedCount) + " / " + std::to_string(poziom.getCoins().size()));
        }

        if(inScores){
            window.clear(sf::Color(30, 30, 30));
            if(fontLoaded){
                sf::Text title(font, "NAJLEPSZE WYNIKI", 42);
                title.setFillColor(sf::Color::Cyan);
                title.setPosition({360.f, 60.f});
                window.draw(title);

                if(scores.empty()){
                    sf::Text emptyText(font, "BRAK ZAPISANYCH WYNIKOW", 42);
                    emptyText.setFillColor(sf::Color::Cyan);
                    emptyText.setPosition({360.f, 180.f});
                    window.draw(emptyText);
                }
                else{
                    const std::size_t limit = std::min<std::size_t>(scores.size(), 10);
                    for(std::size_t i = 0; i < limit; ++i){
                        const std::string line = std::to_string(i + 1) + ". Suma zgonow: " + std::to_string(scores[i].deaths);
                        sf::Text row(font, line, 26);
                        if(i == 0){
                            row.setFillColor(sf::Color::Yellow);
                        }
                        else{
                            row.setFillColor(sf::Color::White);
                        }
                        row.setPosition({360.f, 150.f + static_cast<float>(i) * 44.f});
                        window.draw(row);
                    }
                }

                sf::Text hint(font, "ESC/Enter - powrot", 22);
                hint.setFillColor(sf::Color(180, 180, 180));
                hint.setPosition({380.f, 680.f});
                window.draw(hint);
            }
            window.display();
        }
        else if(inMenu){
            window.clear(sf::Color(128, 128, 128));
            if(menu.has_value()){
                menu->draw(window);
            }
            window.display();
        }
        else if(isPaused){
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
            if(coinText){
                window.draw(*coinText);
            }
            window.draw(pauseOverlay);
            if (menu.has_value()) {
                menu->draw(window);
            }
            window.display();
        }
        else{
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
        if(coinText){
            window.draw(*coinText);
        }
        window.display();
        }
    }

    return 0;
}