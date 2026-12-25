//
// Created by lolmi on 5/4/2025.
//

#include "AutoCorrectApp.h"
#include <Malena/Graphics/TextInput.h>
#include "WordSort.h"

AutoCorrectApp::AutoCorrectApp() : Application(sf::VideoMode({720, 420}, 32),
    "AutoCorrect App", *this), ws("C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/file.txt"),
font("C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/arial.ttf"){}
AutoCorrectApp::AutoCorrectApp(const std::string &filename) : Application(sf::VideoMode({720, 420}, 32),
    "AutoCorrect App", *this), ws(filename),
font("C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/arial.ttf"){}


void AutoCorrectApp::initialization() {
    //initialize textBox and textInput
    textBox.setSize({500, 30});
    textBox.setFillColor(sf::Color::White);
    textBox.setOutlineColor(sf::Color::Black);
    textBox.setPosition({100, 100});
    textBox.setOutlineThickness(3);

    autoCorrect1.setSize({500, 30});
    autoCorrect1.setFillColor(sf::Color::Transparent);
    autoCorrect1.setOutlineColor(sf::Color::Black);
    autoCorrect1.setPosition({100, 135});
    autoCorrect1.setOutlineThickness(1);
    autoCorrect2.setSize({500, 30});
    autoCorrect2.setFillColor(sf::Color::Transparent);
    autoCorrect2.setOutlineColor(sf::Color::Black);
    autoCorrect2.setPosition({100, 170});
    autoCorrect2.setOutlineThickness(1);
    autoCorrect3.setSize({500, 30});
    autoCorrect3.setFillColor(sf::Color::Transparent);
    autoCorrect3.setOutlineColor(sf::Color::Black);
    autoCorrect3.setPosition({100, 205});
    autoCorrect3.setOutlineThickness(1);
    autoCorrect4.setSize({500, 30});
    autoCorrect4.setFillColor(sf::Color::Transparent);
    autoCorrect4.setOutlineColor(sf::Color::Black);
    autoCorrect4.setPosition({100, 240});
    autoCorrect4.setOutlineThickness(1);
    autoCorrect5.setSize({500, 30});
    autoCorrect5.setFillColor(sf::Color::Transparent);
    autoCorrect5.setOutlineColor(sf::Color::Black);
    autoCorrect5.setPosition({100, 275});
    autoCorrect5.setOutlineThickness(1);

    textInput.setPosition({100, 100});
    autoCorrectInput1.setPosition({100, 135});
    autoCorrectInput2.setPosition({100, 170});
    autoCorrectInput3.setPosition({100, 205});
    autoCorrectInput4.setPosition({100, 240});
    autoCorrectInput5.setPosition({100, 275});
    autoCorrectInput1.disableState(ml::Stateful::ENABLED);
    autoCorrectInput2.disableState(ml::Stateful::ENABLED);
    autoCorrectInput3.disableState(ml::Stateful::ENABLED);
    autoCorrectInput4.disableState(ml::Stateful::ENABLED);
    autoCorrectInput5.disableState(ml::Stateful::ENABLED);

    textInput.enableState(ml::Stateful::ENABLED);
    autoCorrect1.enableState(ml::Stateful::ENABLED);
    autoCorrect2.disableState(ml::Stateful::ENABLED);
    autoCorrect3.disableState(ml::Stateful::ENABLED);
    autoCorrect4.disableState(ml::Stateful::ENABLED);
    autoCorrect5.disableState(ml::Stateful::ENABLED);

    //Add each component
    addComponent(textBox);
    addComponent(textInput);
    addComponent(autoCorrect1);
    addComponent(autoCorrect2);
    addComponent(autoCorrect3);
    addComponent(autoCorrect4);
    addComponent(autoCorrect5);
    addComponent(autoCorrectInput1);
    addComponent(autoCorrectInput2);
    addComponent(autoCorrectInput3);
    addComponent(autoCorrectInput4);
    addComponent(autoCorrectInput5);
}

void AutoCorrectApp::registerEvents() {
    //on keyPressed/textEntered, call the getSuggestions function
    textBox.onClick([this]{
        textBox.enableState(ml::Stateful::FOCUSED);
        textBox.setOutlineColor(sf::Color::Blue);
        textInput.enableState(ml::Stateful::ENABLED);
    });

    textBox.onBlur([this](){
        textBox.disableState(ml::Stateful::FOCUSED);
        textBox.setOutlineColor(sf::Color::Black);
        textInput.disableState(ml::Stateful::ENABLED);
    });

    textInput.onKeypress([this](){
        std::string s = textInput.getString();
        textInput.setString(s);
        suggestedStrings.clear();
        std::vector<std::string> topMatches  = ws.getStringSuggestions(5, s);
        for(int i = 0; i < topMatches.size(); i++) {
            suggestedStrings.push_back(topMatches[i]);
        }

        autoCorrect1.enableState(ml::Stateful::ENABLED);
        autoCorrect1.setFillColor(sf::Color::White);
        autoCorrect2.enableState(ml::Stateful::ENABLED);
        autoCorrect2.setFillColor(sf::Color::White);
        autoCorrect3.enableState(ml::Stateful::ENABLED);
        autoCorrect3.setFillColor(sf::Color::White);
        autoCorrect4.enableState(ml::Stateful::ENABLED);
        autoCorrect4.setFillColor(sf::Color::White);
        autoCorrect5.enableState(ml::Stateful::ENABLED);
        autoCorrect5.setFillColor(sf::Color::White);

        autoCorrectInput1.enableState(ml::Stateful::ENABLED);
        autoCorrectInput2.enableState(ml::Stateful::ENABLED);
        autoCorrectInput3.enableState(ml::Stateful::ENABLED);
        autoCorrectInput4.enableState(ml::Stateful::ENABLED);
        autoCorrectInput5.enableState(ml::Stateful::ENABLED);

        autoCorrectInput1.setString(suggestedStrings[0]);
        autoCorrectInput2.setString(suggestedStrings[1]);
        autoCorrectInput3.setString(suggestedStrings[2]);
        autoCorrectInput4.setString(suggestedStrings[3]);
        autoCorrectInput5.setString(suggestedStrings[4]);
    });

    textInput.onUpdate([this](){
        std::string s = textInput.getString();
        textInput.setString(s);
    });

}