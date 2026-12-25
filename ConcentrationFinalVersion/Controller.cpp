//
// Created by lolmi on 11/19/2024.
//

#include "Controller.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

Controller::Controller(int rows, int cols, sf::Vector2u windowSize)
    : grid(rows, cols, windowSize), view(), firstCardSelected(nullptr),
      secondCardSelected(nullptr), score1(0), score2(0), currentPlayer(1){}

//handles the mouse clicks
void Controller::inputHandler(sf::RenderWindow& window) {
  if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
    // Map the mouse position to the world coordinates
    sf::Vector2i pixelPosition = sf::Mouse::getPosition(window);
    sf::Vector2f worldPosition = window.mapPixelToCoords(pixelPosition);

    // Retrieve the clicked card
    Card* clickedCard = grid.getCardAt(sf::Vector2i(worldPosition));
    if (clickedCard && !clickedCard->getIsFaceUp() && !clickedCard->getIsMatched()) {
      if (!firstCardSelected) {
        firstCardSelected = clickedCard;
        firstCardSelected->flip();
        firstCardSelected->setCardColor();
      } else if (!secondCardSelected) {
        secondCardSelected = clickedCard;
        secondCardSelected->flip();
        secondCardSelected->setCardColor();
      }
    }
  }
}

//updates the flow of the game;
void Controller::update() {
  static sf::Clock flipBackClock;
  static bool waitingForFlip = false;

  if (waitingForFlip) {
    // Wait for 1 second before flipping mismatched cards
    if (flipBackClock.getElapsedTime().asSeconds() > 1.0f) {
      firstCardSelected->flip();
      secondCardSelected->flip();
      firstCardSelected->setCardColor();
      secondCardSelected->setCardColor();
      firstCardSelected = nullptr;
      secondCardSelected = nullptr;
      currentPlayer = (currentPlayer == 1) ? 2 : 1;
      waitingForFlip = false;
    }
    return;
  }

  if (firstCardSelected && secondCardSelected) {
    if (firstCardSelected->getValue() == secondCardSelected->getValue()) {
      firstCardSelected->setMatched();
      secondCardSelected->setMatched();
      if (currentPlayer == 1) {
        ++score1;
      } else {
        ++score2;
      }
      firstCardSelected = nullptr;
      secondCardSelected = nullptr;
    } else {
      flipBackClock.restart();  // Start the delay timer
      waitingForFlip = true;   // Enter waiting state
    }
  }
}

//renders the game
void Controller::draw(sf::RenderWindow& window){
  view.draw(grid, window, score1, score2, currentPlayer);
}