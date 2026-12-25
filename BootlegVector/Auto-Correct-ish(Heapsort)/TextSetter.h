//
// Created by lolmi on 5/9/2025.
//

#ifndef TEXTSETTER_H
#define TEXTSETTER_H

#pragma once

#include "C:\Users\lolmi\CLionProjects\Auto-Correct-ish(Heapsort)\cmake-build-debug\_deps\malena-src\include\Malena\Managers\FontManager.h"
#include "C:\Users\lolmi\CLionProjects\Auto-Correct-ish(Heapsort)\cmake-build-debug\_deps\malena-src\include\Malena\Graphics\Shape.h"
namespace ml{
    class TextSetter : public virtual ml::Shape<sf::Text> {
        void registerEvents();

    public:
        using Shape::Shape;
        TextSetter(const sf::Font &font = ml::FontManager::getDefault());
    };
}
#endif //TEXTSETTER_H
