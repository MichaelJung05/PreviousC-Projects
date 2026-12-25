//
// Created by lolmi on 10/7/2024.
//

#include "View.h"

//model is a reference variable so we pass in model
View::View(Counter& hourCounter, Counter& minuteCounter, Counter& secondCounter) : hourCounter(hourCounter), minuteCounter(minuteCounter), secondCounter(secondCounter){
  if(font.loadFromFile("C:/Users/lolmi/CLionProjects/SFMLClock/OpenSans-Bold.ttf")){
    text.setFont(font);
    //set up character size, color, etc
    text.setCharacterSize(24);
  }
}

void View::draw(sf::RenderTarget& window, sf::RenderStates states) const{
  window.draw(text);
}

void View::update(const std::string& formattedTime){
  text.setString(formattedTime);
}

