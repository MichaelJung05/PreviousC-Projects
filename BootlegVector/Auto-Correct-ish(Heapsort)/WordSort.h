//
// Created by lolmi on 5/4/2025.
//

#ifndef WORDSORT_H
#define WORDSORT_H
#include "FileReader.h"
#include "Heap.h"
#include "Word.h"
#include "vector"

//Sorts the fucking words using a heap
//Work on this shit before working on graphics and shit

class WordSort {
    private:
        FileReader wordReader;
        Heap<Word> heapOfWords;
        std::vector<Word> vectorOfWords;
        sf::Font font;
    public:
    //Constructor
    WordSort(const std::string& filename);

    //updates the score/priority of each word in the heap using heuristic function
    const int updateScore(const std::string& typedWord, const std::string& word) const;

    //Returns top N words as a vector of Word objects
    //Try changing return type to string so I can set the textInput in application to draw them
    //const std::vector<Word> getSuggestions(int N, std::string userInput) const;

    const std::vector<std::string> getStringSuggestions(int N, std::string typedWord) const;

};
#endif //WORDSORT_H
