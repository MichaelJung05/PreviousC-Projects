//
// Created by lolmi on 11/24/2024.
//

#ifndef CARDVIEW_H
#define CARDVIEW_H
#include "Card.h"
#include <SFML/Graphics.hpp>
//Draws Card objects

class CardView {
private:
    sf::Font font;
public:
    CardView();
    void draw(const Card& card, sf::RenderWindow& window) const;
};
#endif //CARDVIEW_H
