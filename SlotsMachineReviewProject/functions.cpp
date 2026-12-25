//
// Created by Michael Jung on 9/9/2024.
//
#include "functions.h"
#include <cstdlib>
#include <ctime>
#include <sstream>
std::string filename = "C:/Users/lolmi/CLionProjects/SlotsMachineReviewProject/rules.txt";; //filename

    //output function
    //create random numbers
    //do while loop to continue gameplay
    // Function to output the top and bottom borders
    void output1(const std::vector<int>& numbers) {
        for (int i = 0; i < numbers.size(); i++) {
            std::cout << "+=====+";
        }
        std::cout << "\n";
    }

    void output2(const std::vector<int>& numbers) {
        for (int i = 0; i < numbers.size(); i++) {
            std::cout << "|  " << numbers[i] << "  |";
        }
        std::cout << "\n";
    }



    //generates random numbers for the vector
    std::vector<int> getRandomNumbers(int size) {
            std::vector<int> numbers(size);
            for (int i = 0; i < size; i++) {
                numbers[i] = rand() % 10; // Generates numbers between 0 and 9
                std::cout << "Generated random number: " << numbers[i] << "\n"; // Debugging line
            }
            return numbers;
        }



    //gets next line from rules.txt
    std::string getNextLine(const std::string& filename, std::ifstream& fin) {
            std::string line;
            if(!fin.is_open()) { //if the file is not open, open it
                fin.open(filename);
            }
            if(!fin.fail() && std::getline(fin, line)) { //if it is and doesn't fail, read the next line
                return line;
            }
            return ""; //return the empty string if unable to read
        }

    void readFile(const std::string& filename, int& slotSize, std::vector<std::string>& rules, std::vector<int>& prizes) {
            std::ifstream fin(filename);

            // Check if the file is opened successfully
            if (!fin.is_open()) {
                std::cerr << "Error: Could not open file " << filename << "\n";
                return;
            }

            // Read the slot size from the first line
            std::string line;
            if (std::getline(fin, line)) {
                try {
                    slotSize = std::stoi(line); // First line is slot size
                } catch (const std::invalid_argument&) {
                    std::cerr << "Error: Invalid slot size format in file.\n";
                    fin.close();
                    return;
                }
            } else {
                std::cerr << "Error: Failed to read slot size from file.\n";
                fin.close();
                return;
            }

            // Read rules and prizes
            while (std::getline(fin, line)) {
                rules.push_back(line); // Add rule

                if (std::getline(fin, line)) {
                    try {
                        prizes.push_back(std::stoi(line)); // Add prize
                    } catch (const std::invalid_argument&) {
                        std::cerr << "Error: Invalid prize format in file.\n";
                        fin.close();
                        return;
                    }
                } else {
                    std::cerr << "Error: Expected prize value missing in file.\n";
                    fin.close();
                    return;
                }
            }
            fin.close();
        }

    //alternating number ex. 5959, 3232, 9393
    //Ascending consecutive order ex. 3456, 01234
    //descending consecutive order ex.
    //all the same # 1111
    //half/half ex. 1122
    bool validate(const std::string& slotString, const std::string& ruleFromFileStream) {
        return slotString == ruleFromFileStream;
        }

    //returns a bool to keep going or not
    bool keepGoing(std::string &choice){
            std::cout << "\n Continue? Enter Y or N: ";
            std::cin >> choice;
            return (choice == "Y" || choice == "y");
        }

    //this function runs the slot machine
    void runSlotMachine() {
            // Initialize variables
            int funds = 100; // Starting funds
            int slotSize = 0;
            std::string filename = "rules.txt";
            std::ifstream fin;
            srand(static_cast<unsigned int>(time(0))); // Seed random number generator
            std::vector<std::string> rules;
            std::vector<int> prizes;

            // Read the rules and prizes from the file
            readFile(filename, slotSize, rules, prizes);
            std::vector<int> slots(slotSize);

            std::string choice = "Y"; // Default is to play at least one round
            while (funds > 0 && (choice == "Y" || choice == "y")) {
                int bet;
                std::cout << "Enter the amount to bet: ";
                std::cin >> bet;

                if (bet > funds) {
                    std::cout << "Not enough funds. Try again.\n";
                    continue;
                }

                // Deduct the bet from the player's funds
                funds -= bet;

                // Generate random slot machine numbers
                slots = getRandomNumbers(slotSize);

                // Display the slot machine
                output1(slots);
                output2(slots);
                output1(slots);

                // Convert the slot numbers to a string for comparison
                std::string slotString;
                for (int num : slots) {
                    slotString += std::to_string(num);
                }

                // Check if the player wins
                bool win = false;
                for (size_t i = 0; i < rules.size(); ++i) {
                    if (validate(slotString, rules[i])) {
                        funds += bet * prizes[i]; // Add the prize
                        std::cout << "You win! Description: " << rules[i] << "\n";
                        win = true;
                        break;
                    }
                }

                if (!win) {
                    std::cout << "You lose.\n";
                }

                // Ask if the player wants to continue
                std::cout << "\n Continue? Enter Y or N: ";
                std::cin >> choice;
            }

            std::cout << "Game over. You have " << funds << " credits left.\n";
        }
