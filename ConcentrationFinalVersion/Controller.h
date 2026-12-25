//
// Created by lolmi on 11/19/2024.
//

#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "Grid.h"
#include "ConcentrationView.h"
/**Manages the flow of the game. Handling input, flipping cards, checking matches, updating scores, keeping
and track of turn.
**/

class Controller {
private:
  Grid grid;
  ConcentrationView view;
  Card* firstCardSelected;
  Card* secondCardSelected;
  int score1, score2;
  int currentPlayer;
public:
  Controller(int rows, int cols, sf::Vector2u windowSize);

  void inputHandler(sf::RenderWindow& window); //handles the mouse clicks
  void update(); //updates the flow of the game;
  void draw(sf::RenderWindow& window); //renders the game


};



#endif //CONTROLLER_H
