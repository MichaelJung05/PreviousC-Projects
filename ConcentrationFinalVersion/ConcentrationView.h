//
// Created by lolmi on 11/24/2024.
//

#ifndef CONCENTRATIONVIEW_H
#define CONCENTRATIONVIEW_H
#include <SFML/Graphics.hpp>
#include "CardView.h"
#include "Grid.h"
//Draws Card and Grid objects as well as the text for scores, turns, and winner.

class ConcentrationView {
private:
  CardView cardView;
  sf::Font font;
public:
  ConcentrationView();
  void draw(const Grid& grid, sf::RenderWindow& window, int score1, int score2, int currentPlayer) const;
};
#endif //CONCENTRATIONVIEW_H
