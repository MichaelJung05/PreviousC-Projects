//
// Created by lolmi on 5/4/2025.
//

#include "WordSort.h"

WordSort::WordSort(const std::string &filename) : wordReader(filename) {
    //I built my initial heap of Word objects in the constructor here
    //as well as the vector of Word objects that are going to be scored
    sf::Font font("C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/arial.ttf");
    std::vector<std::string> words = wordReader.getWords();
    for(auto word : words) {
        heapOfWords.push(Word(word, 0, font));
        vectorOfWords.push_back(Word(word, 0, font));
    }
}

//I decided to determine the similarity between two words by first counting how many characters they share
//in the preix, how similar they are in length, and how many characters they share
const int WordSort::updateScore(const std::string &typedWord, const std::string& word) const{
    int score = 0;
    int typedWordLength = typedWord.length(), wordLength = word.length(), prefixScore = 0;
    for(int i = 0; i < std::min(typedWordLength,wordLength); i++) {
        if(typedWord[i] == word[i]) {
            prefixScore = prefixScore + 10;
        }
        else {
            break;
        }
    }

    int lengthDiff = std::abs(static_cast<int>(typedWordLength) - static_cast<int>(wordLength));
    int lengthSimilarityScore = std::max(0, 5 - lengthDiff);

    int matchingCharsScore = 0;
    for(int i = 0;  i < typedWord.length(); i++) {
        for(int j = 0; j < word.length(); j++ ) {
            if(typedWord[i] == word[j]) {
                matchingCharsScore = 2 * (matchingCharsScore + 1);
                break;
            }
        }
    }
    score = prefixScore + matchingCharsScore + lengthSimilarityScore;
    return score;
}

const std::vector<std::string> WordSort::getStringSuggestions(int N, std::string typedWord) const {
    Heap<Word> temp;
    for(const Word& word : vectorOfWords) {
        int score = updateScore(typedWord, word.getWord());
        temp.push(Word(word.getWord(), score, font));
    }

    std::vector<std::string> suggestions;
    for(int i = 0; i < N && !temp.isEmpty(); i++) {
        suggestions.push_back(temp.top().getWord());
        temp.pop();
    }
    return suggestions;
}

// const std::vector<Word> WordSort::getSuggestions(int N, std::string userInput) const {
//     Heap<Word> temp;
//     for(const Word& word : vectorOfWords) {
//         int score = updateScore(userInput, word.getWord());
//         temp.push(Word(word.getWord(), score, font));
//     }
//     std::vector<Word> suggestions;
//
//     for(int i = 0; i < N && !temp.isEmpty(); i++) {
//         suggestions.push_back(temp.top());
//         temp.pop();
//     }
//     return suggestions;
// }