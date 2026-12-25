//
// Created by lolmi on 9/30/2024.
//

#include "Ball.h"

//Ball constructor to create circle
Ball::Ball(float radius, sf::Vector2u windowSize): circle(radius), windowSize(windowSize), velocity(5.f, 3.f){
  circle.setFillColor(sf::Color::Green);
  // circle.setPosition(0, 0);
  circle.setPosition(windowSize.x / 2 - radius, windowSize.y / 2 - radius);
}

//default constructor
Ball::Ball(): circle(0.f), windowSize(sf::Vector2u(2,5)), velocity(0.f, 0.f){}

sf::Color getRandomColor() {
    return sf::Color(rand() % 256, rand() % 256, rand() % 256);
}
void Ball::bounce(){
    //get the current position of the circle
    sf::Vector2f position = circle.getPosition();

    //check for collision with window boundaries and reverse the direction
    if(position.x <= 0 || position.x + 2 * circle.getRadius() >= windowSize.x) { // horizontal
        circle.setFillColor(getRandomColor());
        velocity.x = -velocity.x; //reverses horizontal direction
    }
    if(position.y <= 0 || position.y + 2 * circle.getRadius() >= windowSize.y) { //vertical
        circle.setFillColor(getRandomColor());
        velocity.y = -velocity.y; //reverses the vertical direction
    }

    //move the circle using the velocity vector
    circle.move(velocity);
}
void Ball::draw(sf::RenderTarget& window, sf::RenderStates states) const{
    window.draw(circle, states);
}

void Ball::bounce(const sf::FloatRect& obj1, const sf::FloatRect& obj2) {
        //get the current position of the circle
    sf::Vector2f position = circle.getPosition();

    //check for collision with window boundaries and reverse the direction
    if(Collision::hasCollided(obj1, circle.getGlobalBounds()) ||
        Collision::hasCollided(obj2, circle.getGlobalBounds())) {
        velocity.x = -velocity.x;
    }
    if(position.y <= 0 || position.y + 2 * circle.getRadius() >= windowSize.y) { //vertical
        circle.setFillColor(getRandomColor());
        velocity.y = -velocity.y; //reverses the vertical direction
    }

    //move the circle using the velocity vector
    circle.move(velocity);
}
