//
// Created by lolmi on 11/19/2024.
//

#ifndef CARD_H
#define CARD_H
#include <SFML/Graphics.hpp>

//Instantiates Card objects
class Card {
  private:
    int value; //1, 2, 3, etc
    bool isFaceUp;
    bool isMatched;
    sf::RectangleShape shape; //Card's visual model
    sf::Color currentColor; //Card's current color
    sf::Font font;
  public:
  Card(int value, sf::Vector2f size, sf::Vector2f position);

  //getters
  int getValue() const;
  bool getIsFaceUp() const;
  bool getIsMatched() const;
  sf::FloatRect getGlobalBounds() const;
  sf::RectangleShape getCardShape() const;
  //setters
  void setPosition(sf::Vector2f position);
  void setCardColor();
  //flips the card object
  void flip();
  void setMatched();
};
#endif //CARD_H
