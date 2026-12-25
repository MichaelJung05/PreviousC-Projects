//
// Created by lolmi on 11/28/2024.
//

#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H
#include <SFML/Graphics.hpp>
//Creates the splash screen using SFML attributes

class SplashScreen {
private:
    sf::RectangleShape background;
    sf::Text gameTitle;
    sf::Text myName;
    sf::Text courseInfo;
    sf::Text startButton;
    sf::Font font;
    sf::Texture backgroundImage;

public:
    SplashScreen(sf::Vector2u windowSize);
    void draw(sf::RenderWindow& window) const;
    bool isStartButtonClicked(sf::Vector2f mousePosition) const;
};



#endif //SPLASHSCREEN_H
