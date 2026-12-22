#pragma once

#include <SFML/Graphics.hpp>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>
#include "Gracz.h"
#include "MenuWHG.h"
#include "Poziom.h"
#include "Wyniki.h"

class Gra{
public:
    Gra();
    int run();

private:
    const float WIDTH = 1200.f;
    const float HEIGHT = 800.f;
    const float HUD_HEIGHT = 80.f;

    bool loadAnyFont();
    void processEvents();
    void handleKeyPressed(sf::Keyboard::Key key);
    void handleMenuKey(sf::Keyboard::Key key, bool fromPause);
    void update(float dt);
    void advanceLevel();
    void updateHudTexts();
    void render();
    void drawWorldAndHud();
    void drawScoresScreen();

    sf::RenderWindow window;
    std::vector<std::string> levelFiles;
    std::size_t currentLevel = 0;

    Poziom poziom;
    Gracz gracz;
    int deathsBeforeLevel = 0;
    int totalRunDeaths = 0;
    bool runSaved = false;

    bool inMenu = true;
    bool isPaused = false;
    bool inScores = false;
    std::vector<RunRecord> scores;

    sf::RectangleShape hudBar;
    sf::RectangleShape pauseOverlay;

    sf::Font font;
    bool fontLoaded = false;
    std::optional<sf::Text> deathText;
    std::optional<sf::Text> levelText;
    std::optional<sf::Text> coinText;
    std::optional<Menu> menu;

    sf::Clock clock;
};