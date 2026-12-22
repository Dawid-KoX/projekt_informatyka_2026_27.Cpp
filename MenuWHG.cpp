#include "MenuWHG.h"

Menu::Menu(float width, float height, const sf::Font& font)
    :font(font){
        sf::Text t(font);
        t.setFillColor(sf::Color::Cyan);
        t.setString("Nowa gra");
        t.setPosition(sf::Vector2f(width/3.f, height/(MAX_LICZBA_POZIOMOW + 1)*1.f));
        menu.push_back(t);

        t.setFillColor(sf::Color::White);
        t.setString("Ostatnie wyniki");
        t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f));
        menu.push_back(t);

        t.setFillColor(sf::Color::White);
        t.setString("Wyjscie");
        t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f));
        menu.push_back(t);
}

void Menu::przesunG(){
    if(menu.empty()){
        return;
    }
    if(selectedItem >= 0 && selectedItem < static_cast<int>(menu.size())){
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Style::Regular);
        selectedItem--;
        if(selectedItem < 0){
            selectedItem = static_cast<int>(menu.size()) - 1;
        }
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Style::Bold);
    }
}

void Menu::przesunD(){
    if(menu.empty()){
        return;
    }
    if(selectedItem >= 0 && selectedItem < static_cast<int>(menu.size())){
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Style::Regular);
        selectedItem++;
        if (selectedItem >= static_cast<int>(menu.size())){
            selectedItem = 0;
        }
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Style::Bold);
    }
}

void Menu::setPaused(bool isPaused){
    paused = isPaused;
    if(!menu.empty()){
        if(paused){
            menu[0].setString("Wznow");
        }
        else{
            menu[0].setString("Nowa Gra");
        }
    }
}

void Menu::draw(sf::RenderWindow &window){
    if(paused){
        sf::Text pauseTitle(font, "PAUZA", 48);
        pauseTitle.setFillColor(sf::Color::Yellow);
        pauseTitle.setStyle(sf::Text::Style::Bold);

        const sf::FloatRect bounds = pauseTitle.getLocalBounds();
        pauseTitle.setOrigin({bounds.position.x + bounds.size.x/2.f, bounds.position.y + bounds.size.y/2.f});
        pauseTitle.setPosition({static_cast<float>(window.getSize().x)/2.f, 80.f});
        window.draw(pauseTitle);
    }

    for(std::size_t i = 0; i < menu.size(); ++i){
        window.draw(menu[i]);
    }
}