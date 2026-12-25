//
// Created by lolmi on 5/4/2025.
//

#ifndef FILEREADER_H
#define FILEREADER_H
#include <iostream>
#include <fstream>
#include <vector>

//Reads data from a file and stores it in a vector
class FileReader {
    private:
        std::vector<std::string> data;
    public:
    FileReader(const std::string& filename);
    const std::vector<std::string>& getWords() const;
};
#endif //FILEREADER_H
