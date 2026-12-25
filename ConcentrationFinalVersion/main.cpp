#include <iostream>
#include <SFML/Graphics.hpp>
#include "Controller.h"
#include "SplashScreen.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600, 32), "Memory Card Game (Concentration)");
    window.setFramerateLimit(60);

    // Create objects
    SplashScreen splashScreen(window.getSize());
    bool splashScreenOpen = true;
    Controller game(4, 13, window.getSize());

    // Variable to block residual clicks
    bool clickBlocked = false;

    // Game logic
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            // Handle splash screen events
            if (splashScreenOpen) {
                if (event.type == sf::Event::MouseButtonPressed) {
                    sf::Vector2f worldPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    if(splashScreen.isStartButtonClicked(worldPosition)) {
                        splashScreenOpen = false;
                        clickBlocked = true;
                    }

                }
            }

            // Handle residual clicks after transitioning to the game
            if (!splashScreenOpen && clickBlocked) {
                if (event.type == sf::Event::MouseButtonReleased) {
                    clickBlocked = false; // Unblock input after mouse release
                }
                continue; // Skip further input processing while clicks are blocked
            }

            // Handle game events
            if (!splashScreenOpen) {
                if (event.type == sf::Event::MouseButtonPressed) {
                    game.inputHandler(window);
                }
            }
        }

        window.clear();
        if (splashScreenOpen) {
            splashScreen.draw(window);
        } else {
            game.update();
            game.draw(window);
        }
        window.display();
    }
    return 0;
}
