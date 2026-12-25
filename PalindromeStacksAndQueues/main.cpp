#include <iostream>
#include <string>
#include <cctype>
#include "Queue.h"
#include "Stack.h"
bool isPalindrome(const std::string& word);
int main() {
    std::string word1 = "tacocat";
    std::string word2 = "computer";
    std::string word3 = "Mr. Owl ate my metal worm";

    std::cout << "Is <" << word1 << "> a palindrome? " << (isPalindrome(word1) ? "True" : "False") << "\n";
    std::cout << "Is <" << word2 << "> a palindrome? " << (isPalindrome(word2) ? "True" : "False") << "\n";
    std::cout << "Is <" << word3 << "> a palindrome? " << (isPalindrome(word3) ? "True" : "False") << "\n";

    return 0;
}
bool isPalindrome(const std::string& word){
    Queue<char> q;
    Stack<char> s;

    for(char ch : word){
        //checking if a character is an alphabet
        if(std::isalpha(ch)){
            char lowerCharacter = std::tolower(ch); //converting to lowercase
            q.pushBack(lowerCharacter); //add character to end of queue
            s.push(lowerCharacter); //add character to front of stack
        }
    }

        while(!q.empty() && !s.empty()){
            if(s.top() != q.front()){
                return false;
            }
            q.pop(); //remove element from the front of queue
            s.pop(); //remove element from the top of stack
        }
        return true;
}
