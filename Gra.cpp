#include "Gra.h"

#include <algorithm>
#include <iostream>

Gra::Gra()
    :window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "World's Hardest Game Copy"),
      levelFiles({
          "poziomy/poziom1.txt",
          "poziomy/poziom2.txt",
          "poziomy/poziom3.txt",
          "poziomy/poziom4.txt",
          "poziomy/poziom5.txt"
      }),
    gracz(0.f, 0.f, 200.f, 40.f),
    hudBar({WIDTH, HUD_HEIGHT}),
    pauseOverlay({WIDTH, HEIGHT}){
    window.setFramerateLimit(120);

    hudBar.setPosition({0.f, 0.f});
    hudBar.setFillColor(sf::Color(128, 128, 128));

    pauseOverlay.setPosition({0.f, 0.f});
    pauseOverlay.setFillColor(sf::Color(0, 0, 0, 150));

    fontLoaded = loadAnyFont();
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

        menu.emplace(WIDTH, HEIGHT, font);
    }
    else{
        std::cerr << "Brak czcionki, licznik nie bedzie rysowany.\n" << std::flush;
    }
}

bool Gra::loadAnyFont(){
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

    for (const char* path : candidates){
        if(font.openFromFile(path)){
            std::cerr << "Zaladowano czcionke: " << path << "\n" << std::flush;
            return true;
        }
    }
    return false;
}

int Gra::run(){
    if(levelFiles.empty() || !poziom.loadFromFile(levelFiles[currentLevel])){
        std::cerr << "Nie udalo sie wczytac poziomu: "
                  << (levelFiles.empty() ? "<brak>" : levelFiles[currentLevel])
                  << "\n" << std::flush;
        return 1;
    }

    gracz.setStartPosition(poziom.getPlayerStart().x, poziom.getPlayerStart().y);
    gracz.reset();
    deathsBeforeLevel = gracz.getDeaths();

    clock.restart();

    while(window.isOpen()){
        processEvents();

        float dt = clock.restart().asSeconds();
        if(dt > 0.05f){
            dt = 0.05f;
        }

        if(!inMenu && !isPaused && !inScores){
            update(dt);
        }

        updateHudTexts();
        render();
    }

    return 0;
}

void Gra::processEvents() {
    while(const std::optional event = window.pollEvent()){
        if(event->is<sf::Event::Closed>()){
            window.close();
        }
        if(const auto* key = event->getIf<sf::Event::KeyPressed>()){
            handleKeyPressed(key->code);
        }
    }
}

void Gra::handleKeyPressed(sf::Keyboard::Key key) {
    if(inScores){
        if(key == sf::Keyboard::Key::Escape || key == sf::Keyboard::Key::Enter){
            inScores = false;
            inMenu = !isPaused;
        }
        return;
    }

    if(inMenu && menu.has_value()){
        handleMenuKey(key, false);
        return;
    }

    if(isPaused && menu.has_value()){
        if(key == sf::Keyboard::Key::Escape){
            menu->setPaused(false);
            isPaused = false;
            clock.restart();
            return;
        }
        handleMenuKey(key, true);
        return;
    }

    if(key == sf::Keyboard::Key::Escape && menu.has_value()){
        menu->setPaused(true);
        isPaused = true;
    }
}

void Gra::handleMenuKey(sf::Keyboard::Key key, bool fromPause){
    if(key == sf::Keyboard::Key::Up){
        menu->przesunG();
    }
    else if(key == sf::Keyboard::Key::Down){
        menu->przesunD();
    }
    else if(key == sf::Keyboard::Key::Enter){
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
            isPaused = fromPause;
        }
        else if(selected == 2){
            window.close();
        }
    }
}

void Gra::update(float dt){
    gracz.move(dt);
    gracz.clampToBounds(WIDTH, HEIGHT);
    poziom.resolveWallCollision(gracz);
    poziom.update(dt);

    if(poziom.checkCollision(gracz)){
        poziom.resetCoins();
        gracz.reset();
    }

    for(auto& coin : poziom.getCoins()){
        if(gracz.collideMoneta(coin)){
            coin.collect();
        }
    }

    if(poziom.ifPlayerFin(gracz) && poziom.allCoinsCollected()){
        advanceLevel();
    }
}

void Gra::advanceLevel(){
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
        if(menu.has_value()){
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

void Gra::updateHudTexts(){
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
}

void Gra::render(){
    if(inScores){
        drawScoresScreen();
    }
    else if(inMenu){
        window.clear(sf::Color(128, 128, 128));
        if(menu.has_value()){
            menu->draw(window);
        }
    }
    else if(isPaused){
        drawWorldAndHud();
        window.draw(pauseOverlay);
        if(menu.has_value()){
            menu->draw(window);
        }
    }
    else{
        drawWorldAndHud();
    }
    window.display();
}

void Gra::drawWorldAndHud(){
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
}

void Gra::drawScoresScreen(){
    window.clear(sf::Color(30, 30, 30));
    if(!fontLoaded){
        return;
    }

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
            row.setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
            row.setPosition({360.f, 150.f + static_cast<float>(i) * 44.f});
            window.draw(row);
        }
    }

    sf::Text hint(font, "ESC/Enter - powrot", 22);
    hint.setFillColor(sf::Color(180, 180, 180));
    hint.setPosition({380.f, 680.f});
    window.draw(hint);
}