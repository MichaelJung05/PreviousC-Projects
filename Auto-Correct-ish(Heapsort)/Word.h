//
// Created by lolmi on 5/4/2025.
//

#ifndef WORD_H
#define WORD_H
#include <SFML/Graphics.hpp>
#include <string>

//inherits sf Text so we set the fucking font and  fucking text size
class Word : public sf::Text{
    private:
        int score;
        std::string word;
    public:
    Word(const std::string& word, int score, const sf::Font& font);

    void setScore(int score);
    int getScore() const;
    std::string getWord() const;

    bool operator<(const Word& otherWord) const;
    bool operator<=(const Word& otherWord) const;
    bool operator>(const Word& otherWord) const;

};
#endif //WORD_H
