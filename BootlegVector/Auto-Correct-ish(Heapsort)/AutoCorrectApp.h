//
// Created by lolmi on 5/4/2025.
//

#ifndef AUTOCORRECTAPP_H
#define AUTOCORRECTAPP_H
#include <Malena/common.hpp>
#include <Malena/Graphics/TextBox.h>
#include <Malena/Graphics/TextInput.h>
#include "BoxWithText.h"
#include "WordSort.h"
#include <vector>

//Brings all this shit together
//The TextInput class is currently not implemented so ask Dave what to do
class AutoCorrectApp : public ml::Application{
    private:
        ml::TextInput textInput;
        ml::TextBox textBox;
        ml::BoxWithText autoCorrectInput1;
        ml::BoxWithText autoCorrectInput2;
        ml::BoxWithText autoCorrectInput3;
        ml::BoxWithText autoCorrectInput4;
        ml::BoxWithText autoCorrectInput5;
        ml::TextBox autoCorrect1;
        ml::TextBox autoCorrect2;
        ml::TextBox autoCorrect3;
        ml::TextBox autoCorrect4;
        ml::TextBox autoCorrect5;

        WordSort ws;
        std::vector<std::string> suggestedStrings;
        sf::Font font;
    public:
        AutoCorrectApp();
        AutoCorrectApp(const std::string &filename);

        void initialization() override;
        void registerEvents() override;
};
#endif //AUTOCORRECTAPP_H
