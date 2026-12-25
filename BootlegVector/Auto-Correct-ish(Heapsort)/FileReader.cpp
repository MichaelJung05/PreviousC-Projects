//
// Created by lolmi on 5/4/2025.
//

#include "FileReader.h"

//Literally just reads in words from a file

FileReader::FileReader(const std::string &filename) {
    std::ifstream fin(filename);
    std::string word;
    if(!fin) {
        std::cout << "Couldn't find or open file";
    }
    while(fin >> word) {
        data.push_back(word);
    }
    fin.close();
}

const std::vector<std::string> & FileReader::getWords() const {
    return data;
}
