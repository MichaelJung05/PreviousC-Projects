//
// Created by lolmi on 11/19/2024.
//

#include "Card.h"

Card::Card(int value, sf::Vector2f size, sf::Vector2f position) : value(value), isFaceUp(false), isMatched(false), currentColor(sf::Color::Red){
  shape.setSize(size);
  shape.setPosition(position);
  shape.setFillColor(currentColor);
  if (!font.loadFromFile("OpenSans-Bold.ttf")) {
    // Handle error if needed
    throw std::runtime_error("Font failed to load");
  }
}

int Card::getValue() const{ return value;}
bool Card::getIsFaceUp() const{ return isFaceUp;}
bool Card::getIsMatched()const { return isMatched; }

//flips the card object
void Card::flip(){
  isFaceUp = !isFaceUp;
}

void Card::setMatched(){
  isMatched = true;
}

sf::FloatRect Card::getGlobalBounds() const {
  return shape.getGlobalBounds();
}
sf::RectangleShape Card::getCardShape() const {
  return shape;
}

void Card::setPosition(sf::Vector2f position){
  shape.setPosition(position);
}

void Card::setCardColor() {
  // Set the color based on whether the card is face up or matched
  if (isFaceUp || isMatched) {
    shape.setFillColor(sf::Color::White);  // Face-up or matched cards are white
  } else {
    shape.setFillColor(sf::Color::Red);  // Face-down cards are red
  }
}
