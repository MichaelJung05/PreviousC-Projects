#include <iostream>
#include <SFML/Graphics.hpp>
#include "Controller.h"

/**
 *A card class will handle the card’s state (face up or down) and the card’s value (color and rank)
 *The grid class will distribute the cards randomly into a grid
 *The game class manages the logic of the game
 *Model - would be the Card and Grid class
 *View - a CardView class displays the cards. The GameView class displays the game elements
 *Controller - would be the game class
 *Two counter objects would be used to update player scores and track who wins

 ***/


int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600, 32), "Concentration");
    window.setFramerateLimit(60);

    //create objects
    Controller game(4, 13, window.getSize());

    //game logic
    while(window.isOpen())
    {
        sf::Event event;
        while(window.pollEvent(event)){
            if (event.type == sf::Event::Closed){
                window.close();
            }
        }

        game.inputHandler(window);
        game.update();

        window.clear();
        game.draw(window);
        window.display();
    }
    return 0;
}
