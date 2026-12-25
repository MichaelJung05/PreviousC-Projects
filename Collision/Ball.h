//
// Created by lolmi on 9/30/2024.
//
#include <SFML/Graphics.hpp>
#include "Collision.h"
#ifndef BALL_H
#define BALL_H

class Ball:public sf::Drawable { //polymorphism, inherits the Drawable class
private:
  sf::CircleShape circle; //Circle shape object
  sf::Vector2f velocity; //velocity object
  sf::Vector2u windowSize; //vector from another type of vector
 public:
    Ball(float radius, sf::Vector2u windowSize);
    Ball(); // empty/default constructor
    void bounce();
    void bounce(const sf::FloatRect& obj1, const sf::FloatRect& obj2);
    virtual void draw(sf::RenderTarget& window, sf::RenderStates states) const;
};

#endif //BALL_H
