#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#define MAX_LICZBA_POZIOMOW 3

class Menu{
    private:
        const sf::Font& font;
        std::vector<sf::Text> menu;
        int selectedItem = 0;
        bool paused = false;
    public:
        Menu(float width, float height, const sf::Font& font);
        ~Menu() {};
	    void przesunG();//przesun do gory
	    void przesunD();//przesun w dol
	    int getSelectedItem() {return selectedItem;}//zwroc poziom menu
        void setPaused(bool isPaused);
        bool isPaused() const {return paused;}
	    void draw(sf::RenderWindow &window);//rysuj menu w oknie
};