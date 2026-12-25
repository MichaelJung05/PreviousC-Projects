#include <iostream>
#include "functions.h"
#include <sstream>
#include <fstream>
int main()
{
    srand(static_cast<unsigned int>(time(0))); // Seed random number generator
    runSlotMachine();

    // int funds = 100; // Starting funds
    // int slotSize;
    std::string filename = "C:/Users/lolmi/CLionProjects/SlotsMachineReviewProject/rules.txt";
    // std::ifstream fin;
    // srand(static_cast<unsigned int>(time(0))); // Seed random number generator
    // std::vector<std::string> rules;
    // std::vector<int> prizes;
    //
    // // Read the rules and prizes from the file
    // readFile(filename, slotSize, rules, prizes);
    // std::cout<< slotSize;
    // std::vector<int> slots(slotSize);
    // slots = getRandomNumbers(slotSize);
    // output1(slots);
    // output2(slots);
    // output1(slots);
    return 0;
}
