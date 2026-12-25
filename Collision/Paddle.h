//
// Created by lolmi on 10/1/2024.
//

#ifndef PADDLE_H
#define PADDLE_H
/*allows user to decide:
* what key makes it go up/down
* size of bar - inherited from RectangleShape class
* speed of bar
* Color - inherited from RectangleShape class
* */
#include <SFML/Graphics.hpp>

class Paddle : public sf::RectangleShape {
private:
    sf::Keyboard::Key up, down;
    float speed;
public:
    void eventHandler(sf::RenderWindow& window, sf::Event event);
    void setKeys(const sf::Keyboard::Key &up, const sf::Keyboard::Key &down);
    void setSpeed(float speed);
};

#endif //PADDLE_H
