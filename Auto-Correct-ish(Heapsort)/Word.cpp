//
// Created by lolmi on 5/4/2025.
//

#include "Word.h"

Word::Word(const std::string &word, int score, const sf::Font& font) :
 word(word), score(score), sf::Text(font, word, 10){
}

void Word::setScore(int score) {
    this->score = score;
}

int Word::getScore() const {
    return score;
}

std::string Word::getWord() const {
    return word;
}

bool Word::operator<(const Word &otherWord) const {
    return score < otherWord.score;
}

bool Word::operator>(const Word &otherWord) const {
    return score > otherWord.score;
}

bool Word::operator<=(const Word &otherWord) const {
    return score <= otherWord.score;
}
