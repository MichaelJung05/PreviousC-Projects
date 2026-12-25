//
// Created by lolmi on 11/24/2024.
//

#include "CardView.h"

CardView::CardView() {
    if (!font.loadFromFile("OpenSans-Bold.ttf")) {
        throw std::runtime_error("Font failed to load");
    }
}

void CardView::draw(const Card& card, sf::RenderWindow& window) const{
    window.draw(card.getCardShape());

    // Draw the card value if it is face up or matched
    if (card.getIsFaceUp() || card.getIsMatched()) {
        sf::Text cardText;
        cardText.setFont(font);
        cardText.setString(std::to_string(card.getValue()));
        cardText.setCharacterSize(20);
        cardText.setFillColor(sf::Color::Black);
        cardText.setPosition(card.getGlobalBounds().left, card.getGlobalBounds().top);
        window.draw(cardText);
    }
}
