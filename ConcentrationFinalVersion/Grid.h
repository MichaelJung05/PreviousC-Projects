//
// Created by lolmi on 11/24/2024.
//

#ifndef GRID_H
#define GRID_H
#include <vector>
#include "Card.h"
#include "CardView.h"

class Grid {
  private:
    std::vector<Card> cards; //cards in the grid
    int rows, cols; //dimensions of the grid should be 4 x 13 by default
  CardView cardView;
  public:
    Grid(int rows, int cols, sf::Vector2u windowSize);

    Card* getCardAt(sf::Vector2i mousePosition); //get the card that the player clicks
    void shuffleCards();

    const std::vector<Card>& getCards() const;
    void draw(sf::RenderWindow& window) const;
};



#endif //GRID_H
