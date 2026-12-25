//
// Created by lolmi on 10/7/2024.
//

#ifndef VIEW_H
#define VIEW_H
#include "Counter.h"
#include <SFML/Graphics.hpp>

/*The View class uses the Counter class to present a view.
 *It uses the string displayTime to print the time.
 *It inherits the Drawable class to draw, and Counter class to access all the Counter class methods
*/
class View : public sf::Drawable{
    Counter& hourCounter;
    Counter& minuteCounter;
    Counter& secondCounter;
    sf::Text text;
    sf::Font font;
    public:
      View(Counter& hourCounter, Counter& minuteCounter, Counter& secondCounter);
      virtual void draw(sf::RenderTarget& window, sf::RenderStates states) const override;
      void update(const std::string& formattedTime);
};
#endif //VIEW_H
