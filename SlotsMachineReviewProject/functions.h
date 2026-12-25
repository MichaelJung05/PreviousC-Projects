//
// Created by Michael Jung on 9/9/2024.
//
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>
#include <iostream>
#include <fstream>
#include <vector>
void output1(const std::vector<int>& numbers); //output functions
void output2(const std::vector<int>& numbers);
std::vector<int> getRandomNumbers(int size); //randomizes number in each slot
std::string getNextLine(const std::string& filename, std::ifstream& fin); //reads next line from file
bool keepGoing(std::string &choice);
bool validate(const std::string& slotString, const std::string& ruleFromFileStream);
void readFile(const std::string& filename, int& slotSize, std::vector<std::string>& rules, std::vector<int>& prizes);
void runSlotMachine();
#endif //FUNCTIONS_H
