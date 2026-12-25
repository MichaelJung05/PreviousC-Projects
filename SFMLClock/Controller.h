//
// Created by lolmi on 10/7/2024.
//

#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "Counter.h"
#include "View.h"
#include <SFML/Graphics.hpp>

/*Manages the interaction between the user and counters. Handles the conversion
 *of the hour from 24 hr to 12-hr format. Handles user input (keyboard events) and
 * adjusts the counter values accordingly
 */
class Controller {
    private:
      Counter& hourCounter;
      Counter& minuteCounter;
      Counter& secondCounter;
      View& view;
    public:
      Controller(Counter& hourCounter, Counter& minuteCounter, Counter& secondCounter, View& view);
      void eventHandler(sf::RenderWindow&, sf::Event event);
      void updateTime();
      void convertToAMPM();
};
#endif //CONTROLLER_H
