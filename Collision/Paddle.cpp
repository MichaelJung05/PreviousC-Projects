//
// Created by lolmi on 10/1/2024.
//

#include "Paddle.h"


//event handler
void Paddle::eventHandler(sf::RenderWindow& window, sf::Event event){
    if(sf::Keyboard::isKeyPressed(up)) {
        move(0, -speed);
    }
    else if(sf::Keyboard::isKeyPressed(down)) {
        move(0, speed);
    }
}
//set keys
void Paddle::setKeys(const sf::Keyboard::Key &up, const sf::Keyboard::Key &down) {
    Paddle::up = up;
    Paddle::down = down;
}
//set speed
void Paddle::setSpeed(float speed) {
    Paddle::speed = speed;
}