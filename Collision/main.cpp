#include <iostream>
#include "Paddle.h"
#include "Ball.h"
#include "Collision.h"

int main() {
    //window
    sf::RenderWindow window(sf::VideoMode(720, 420, 32), "Event Handling");
    window.setFramerateLimit(60);

    //Game objects
    Ball ball(50.f, window.getSize());
    Paddle leftPaddle, rightPaddle;

    //Paddle Settings
    leftPaddle.setSize({25, 100});
    rightPaddle.setSize({25, 200});
    rightPaddle.setFillColor(sf::Color::Yellow);
    leftPaddle.setFillColor(sf::Color::Blue);
    leftPaddle.setSpeed(5.f);
    rightPaddle.setSpeed(10.f);

    //Setting Paddle positions
    rightPaddle.setPosition({window.getSize().x - rightPaddle.getSize().x, 0});
    leftPaddle.setPosition(0,0);

    //setting Paddle controls
    leftPaddle.setKeys(sf::Keyboard::W, sf::Keyboard::S);
    rightPaddle.setKeys(sf::Keyboard::Up, sf::Keyboard::Down);

    //Main game loop
    while(window.isOpen())
    {
        sf::Event event;
        while(window.pollEvent(event)){
            if (event.type == sf::Event::Closed){
                window.close();
            }
        }
        //handing paddle movement
        leftPaddle.eventHandler(window, event);
        rightPaddle.eventHandler(window, event);

        //Ball movement and bouncing
        ball.bounce(leftPaddle.getGlobalBounds(), rightPaddle.getGlobalBounds());

        //Rendering
        window.clear(sf::Color::Black);
        window.draw(ball);
        window.draw(leftPaddle);
        window.draw(rightPaddle);
        window.display();
    }
    return 0;
}
