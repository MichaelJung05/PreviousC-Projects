//
// Created by lolmi on 5/9/2025.
//

#pragma once


#include "TextSetter.h"
namespace ml
{
    TextSetter::TextSetter(const sf::Font &font) : Shape<sf::Text>(font)
    {
        registerEvents();
    }
} // namespace ml

void ml::TextSetter::registerEvents()
{
    onTextEntered([this](Event event) {
        if (checkState(ENABLED))
        {
            std::string text = getString();
            setString(text);
        }
    });
}
