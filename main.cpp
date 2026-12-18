#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <string>
#include "Gracz.h"
#include "Przeciwnik.h"
#include "Poziom.h"

namespace {
bool loadAnyFont(sf::Font& font) {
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

    for (const char* path : candidates) {
        if (font.openFromFile(path)) {
            std::cerr << "Zaladowano czcionke: " << path << "\n" << std::flush;
            return true;
        }
    }
    return false;
}
} // namespace

int main() {
    const float WIDTH = 1200.f;
    const float HEIGHT = 800.f;
    const float HUD_HEIGHT = 80.f;

    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "Test");
    window.setFramerateLimit(120);

    Gracz gracz(600.f, 440.f, 200.f, 40.f);
    Poziom poziom({600.f, 440.f}, sf::FloatRect({1050.f, 150.f}, {80.f, 550.f}));
    poziom.addWall({500.f, 200.f}, {40.f, 300.f});
    poziom.addObstacle(Przeciwnik(sf::Vector2f{200.f, 200.f}, sf::Vector2f{600.f, 200.f}, true));
    poziom.addObstacle(Przeciwnik(sf::Vector2f{400.f, 400.f}, 120.f, 0.f));

    sf::RectangleShape hudBar({WIDTH, HUD_HEIGHT});
    hudBar.setPosition({0.f, 0.f});
    hudBar.setFillColor(sf::Color(128, 128, 128));

    sf::Font font;
    const bool fontLoaded = loadAnyFont(font);

    std::optional<sf::Text> deathText;
    if (fontLoaded) {
        deathText.emplace(font, "Zgony: 0", 24);
        deathText->setFillColor(sf::Color::White);
        deathText->setPosition({20.f, 20.f});
    } else {
        std::cerr << "Brak czcionki, licznik nie bedzie rysowany.\n" << std::flush;
    }

    int lastDeaths = gracz.getDeaths();
    sf::Clock clock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) {
            dt = 0.05f;
        }

        gracz.move(dt);
        gracz.clampToBounds(WIDTH, HEIGHT);
        poziom.resolveWallCollision(gracz);
        poziom.update(dt);

        if (poziom.checkCollision(gracz)) {
            gracz.reset();
        }

        if (poziom.ifPlayerFin(gracz)) {
            gracz.reset();
        }

        const int currentDeaths = gracz.getDeaths();
        if (deathText && currentDeaths != lastDeaths) {
            deathText->setString("Zgony: " + std::to_string(currentDeaths));
            lastDeaths = currentDeaths;
        }

        window.clear(sf::Color::White);
        poziom.draw(window);
        gracz.draw(window);
        window.draw(hudBar);
        if (deathText) {
            window.draw(*deathText);
        }
        window.display();
    }

    return 0;
}