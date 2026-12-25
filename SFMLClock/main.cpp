#include <iostream>
#include <SFML/Graphics.hpp>
#include "Counter.h"
#include "View.h"
#include "Controller.h"

int main() {
    //SFML Window
    sf::RenderWindow window(sf::VideoMode(500, 500, 32), "Clock");
    window.setFramerateLimit((60));
    //Counters
    Counter hourCounter(0);
    Counter minuteCounter(0);
    Counter secondCounter(0);
    /*View and Controller,
     *decrement and increment
     *hour with Up and Down keys,
     * minute with Left and Right Keys
     * second with O and P Keys
     */
    View view(hourCounter, minuteCounter, secondCounter);
    Controller controller(hourCounter, minuteCounter, secondCounter, view);
    sf::Clock clock; //clock to update time in real-time
    while(window.isOpen())
    {
        sf::Event event;
        while(window.pollEvent(event)){
            if (event.type == sf::Event::Closed){
                window.close();
            }
            controller.eventHandler(window, event);
        }
        //update clock every second
        if(clock.getElapsedTime().asSeconds() >= 1) {
            controller.updateTime(); //update time every second, updating the time with the keys does not change the other counters.
            clock.restart(); //restart clock
        }
        window.clear();
        window.draw(view);
        window.display();
    }
    return 0;
}
