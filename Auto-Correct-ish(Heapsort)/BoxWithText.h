//
// Created by lolmi on 5/8/2025.
//

#ifndef BOXWITHTEXT_H
#define BOXWITHTEXT_H

#pragma once
#include "C:\Users\lolmi\CLionProjects\Auto-Correct-ish(Heapsort)\cmake-build-debug\_deps\malena-src\include\Malena\Graphics\Typer.h"
#include "TextSetter.h"
namespace ml
{
    class BoxWithText :  public ml::UIComponent {
        ml::Typer typer;
        ml::TextSetter textSetter;

    protected:
        void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

    public:
        BoxWithText();
        void setPosition(const sf::Vector2f &position) override;
        sf::Vector2f getPosition() const override;
        [[nodiscard]] sf::FloatRect getGlobalBounds() const override;
        void enableState(Stateful::State state);
        //I added these functions
        void setString(const std::string& str);
        std::string getString() const;
    };
}




#endif //BOXWITHTEXT_H
