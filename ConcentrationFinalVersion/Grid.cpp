//
// Created by lolmi on 11/24/2024.
//

#include "Grid.h"
#include <algorithm>
#include <random>
#include <iostream>
Grid::Grid(int rows, int cols, sf::Vector2u windowSize) : rows(rows), cols(cols){
  //Generate the card values, which are pairs of numbers;
  std::vector<int> values;
  for(int i = 0; i < (rows * cols) / 2; ++i){
    values.push_back(i);
    values.push_back(i);
  }

  //shuffle the values
  std::shuffle(values.begin(), values.end(), std::mt19937{std::random_device{}()});

  //create the card objects with spacing
  float padding = 5.0f;
  float cardWidth = (windowSize.x - (cols + 1) * padding) / cols;
  float cardHeight = ((windowSize.y - 50) - (rows + 1) * padding) / rows;
  sf::Vector2f cardSize(cardWidth, cardHeight);

  for(int i = 0; i < rows; i++){
    for(int j = 0; j < cols; j++){
      sf::Vector2f position(
          padding + j * (cardWidth + padding),
          50 + padding + i * (cardHeight + padding)
      );
      cards.emplace_back(values[i * cols + j], cardSize, position);
    }
  }
}

Card* Grid::getCardAt(sf::Vector2i mousePosition){
  for(auto& card : cards){
    if(card.getGlobalBounds().contains(sf::Vector2f(mousePosition))){
      std::cout << "Card clicked with value: " << card.getValue() << "\n";
      return &card;
    }
  }
  return nullptr;
}

void Grid::shuffleCards(){
  std::random_shuffle(cards.begin(), cards.end());
}

const std::vector<Card>& Grid::getCards() const{
  return cards;
}

void Grid::draw(sf::RenderWindow& window) const{
  for(const auto& card : cards){
    cardView.draw(card, window);
  }
}

