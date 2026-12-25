//
// Created by lolmi on 5/8/2025.
//

#include "BoxWithText.h"
#include <Malena/Traits/Stateful.h>

namespace ml
{
    BoxWithText::BoxWithText()
    {
        //initialize typer and cursor
        // typer.setFillColor(sf::Color::Black);
        // typer.setState(ml::Stateful::ENABLED, true);
        // enableState(Stateful::FOCUSED);

        textSetter.setFillColor(sf::Color::Black);
        textSetter.setState(ml::Stateful::ENABLED, true);
        enableState(Stateful::FOCUSED);
    }

    void BoxWithText::draw(sf::RenderTarget &target, sf::RenderStates states) const
    {
        textSetter.draw(target, states);
    }

    void BoxWithText::setPosition(const sf::Vector2f &position)
    {
        textSetter.setPosition(position);
    }

    sf::Vector2f BoxWithText::getPosition() const
    {
          sf::Vector2f temp = {100,100};
          return temp;
    }

    sf::FloatRect BoxWithText::getGlobalBounds() const
    {
         sf::FloatRect temp;
        return temp;
    }

    void BoxWithText::enableState(const Stateful::State state)
    {
        Stateful::enableState(state);
        typer.enableState(state);
    }


    //added these functions
    void BoxWithText::setString(const std::string& str)
    {
        textSetter.setString(str);
    }
    std::string BoxWithText::getString() const
    {
        return textSetter.getString();
    }
} // namespace ml
