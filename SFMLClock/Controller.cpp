//
// Created by lolmi on 10/7/2024.
//

#include "Controller.h"
Controller::Controller(Counter& hourCounter, Counter& minuteCounter, Counter& secondCounter, View& view) :hourCounter(hourCounter), minuteCounter(minuteCounter), secondCounter(secondCounter), view(view){}

void Controller::eventHandler(sf::RenderWindow&, sf::Event event) {
    if(event.type == sf::Event::KeyPressed){
        //if the Up key is pressed, increment the hour counter
        if(event.key.code == sf::Keyboard::Up) {
            ++hourCounter;
            if(hourCounter.getNumber() > 23){
                hourCounter.setHourNumber(0);
            }
        }
        //if the Down key is pressed, decrement the hour counter
        if (event.key.code == sf::Keyboard::Down) {
            --hourCounter;
            if(hourCounter.getNumber() < 0) {
                hourCounter.setHourNumber(23);
            }
        }
        //if the Right key is pressed, increment the minute counter
        if(event.key.code == sf::Keyboard::Right) {
            ++minuteCounter;
            if(minuteCounter.getNumber() > 59) {
                minuteCounter.setMinuteNumber(0);
                hourCounter+=1;
                if(hourCounter.getNumber() > 23) {
                    hourCounter.setHourNumber(0);
                }
            }
        }
        //if the Left key is pressed, decrement the minute counter
        if(event.key.code == sf::Keyboard::Left) {
            --minuteCounter;
            if(minuteCounter.getNumber() < 0) {
                minuteCounter.setHourNumber(59);
                hourCounter -= 1;
                if(hourCounter.getNumber() < 0) {
                    hourCounter.setHourNumber(23);
                }
            }
        }
        //if the  + key is pressed, increment the second counter
        if(event.key.code == sf::Keyboard::P) {
            ++secondCounter;
            if(secondCounter.getNumber() >59) {
                secondCounter.setMinuteNumber(0); // logic for setMinuteNumber works for seconds
                minuteCounter +=1;
                if(minuteCounter.getNumber() > 59) {
                    minuteCounter.setMinuteNumber(0);
                    hourCounter += 1;
                    if(hourCounter.getNumber() > 23) {
                        hourCounter.setHourNumber(0);
                    }
                }
            }
        }
        //if the -  key is pressed, decrement the second counter
        if(event.key.code == sf::Keyboard::O) {
            --secondCounter;
            if(secondCounter.getNumber() < 0) {
                secondCounter.setMinuteNumber(59);
                minuteCounter -= 1;
                if(minuteCounter.getNumber() < 0) {
                    minuteCounter.setMinuteNumber(59);
                    hourCounter -= 1;
                    if(hourCounter.getNumber() < 0) {
                        hourCounter.setHourNumber(23);
                    }
                }
            }
        }
        convertToAMPM();
    }
}

void Controller::updateTime() {
    if(secondCounter.getNumber() == 59 ){
        secondCounter.setMinuteNumber(0); //the logic for setMinuteNumber works for the second counter too
        if(minuteCounter.getNumber() == 59) {
            minuteCounter.setHourNumber(0);
            hourCounter += 1; //increment hour if minute wraps around
        } else {
            minuteCounter += 1; //increment minutes if seconds wrap around
        }
    } else {
        secondCounter += 1; //increment seconds
    }

    if(hourCounter.getNumber() == 24) {
        hourCounter.setHourNumber(0);
    }
    convertToAMPM();
}
void Controller::convertToAMPM() {
    int hour = hourCounter.getNumber();
    std::string ampm = "AM";

    //convert 24 hr format to 12 hr format
    if(hour == 0){
        hour = 12;
    } else if(hour == 12) {
        ampm = "PM";
    }
    else if (hour > 12) {
        hour -= 12;
        ampm = "PM";
    }

    //Pass formatted time string to the View class
    std::string formattedTime = std::to_string(hour) + " : " +
        (minuteCounter.getNumber() < 10 ? "0" : "") + //if minute is less than 10, add a 0 in front of the string
        std::to_string(minuteCounter.getNumber()) + " : " +
        (secondCounter.getNumber() < 10 ? "0" : "") + //if second is less than 10, add a 0 in front of the string
        std::to_string(secondCounter.getNumber()) + " " + ampm;
    //Call the View's method to display it
    view.update(formattedTime);
}

