//
// Created by lolmi on 11/29/2024.
//

#include "SplashScreen.h"
#include "SplashScreen.h"

SplashScreen::SplashScreen(sf::Vector2u windowSize) {
    // Loading font
    if (!font.loadFromFile("OpenSans-Bold.ttf")) {
        throw std::runtime_error("Failed to load font!");
    }

    // Set up background
    if (backgroundImage.loadFromFile("SplashScreenImage.png")) {
        background.setSize(sf::Vector2f(windowSize.x, windowSize.y));
        background.setTexture(&backgroundImage);
    } else {
        //if image fails to load, use static color
        background.setFillColor(sf::Color(50, 50, 50));
    }

    // title of the game
    gameTitle.setFont(font);
    gameTitle.setString("Concentration");
    gameTitle.setCharacterSize(48);
    gameTitle.setFillColor(sf::Color::White);
    gameTitle.setPosition(windowSize.x / 2.0f - 150.0f, 50.0f);

    //my name
    myName.setFont(font);
    myName.setString("Michael Jung");
    myName.setCharacterSize(24);
    myName.setFillColor(sf::Color::White);
    myName.setPosition(windowSize.x / 2.0f - 75.0f, 150.0f);

    //course information
    courseInfo.setFont(font);
    courseInfo.setString("Course: CS 003A\nCRN: 72623\nTerm: Fall 2024");
    courseInfo.setCharacterSize(20);
    courseInfo.setFillColor(sf::Color::White);
    courseInfo.setPosition(windowSize.x / 2.0f - 100.0f, 200.0f);

    //start button
    startButton.setFont(font);
    startButton.setString("START GAME");
    startButton.setCharacterSize(32);
    startButton.setFillColor(sf::Color::Green);
    sf::FloatRect buttonBounds = startButton.getLocalBounds();
    startButton.setOrigin(buttonBounds.left + buttonBounds.width / 2.0f, buttonBounds.top + buttonBounds.height / 2.0f);
    startButton.setPosition(windowSize.x / 2.0f, windowSize.y - 100.0f);

}

void SplashScreen::draw(sf::RenderWindow& window) const {
    window.draw(background);
    window.draw(gameTitle);
    window.draw(myName);
    window.draw(courseInfo);
    window.draw(startButton);
}

bool SplashScreen::isStartButtonClicked(sf::Vector2f mousePosition) const {
    sf::FloatRect buttonBounds = startButton.getGlobalBounds();
    return buttonBounds.contains(static_cast<sf::Vector2f>(mousePosition));
}
