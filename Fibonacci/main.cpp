#include <iostream>
#include "Timer.h"
int recursiveFibonacci(int n);
int iterativeFibonacci(int n);
int main() {
    Timer t1;
    t1.start();
        recursiveFibonacci(40);
    t1.end();
    std::cout << "It took " << t1.getDuration() << " seconds to run recursiveFibonacci for the 40th term" << "\n";


    Timer t2;
    t2.start();
        iterativeFibonacci(40);
    t2.end();
    std::cout << "It took " << t2.getDuration() << " seconds to run iterativeFibonacci for the 40th term" << "\n";
    return 0;
}

//the first two numbers are 0 and 1
//formula for Fibonacci sequence F(n) = F(n-1) + F(n-2)
//F(0) = 0, F(1) = 1
//returns the nth number, not the timeline
int recursiveFibonacci(int n) {
    if(n <= 1) {
        return n;
    }
    else {
        return recursiveFibonacci(n-1) + recursiveFibonacci(n-2);
    }
}

int iterativeFibonacci(int n) {
    int prepreviousNumber = 0;
    int previousNumber = 0;
    int currentNumber = 1;
    for(int i = 1; i < n; i++) {
        prepreviousNumber = previousNumber;
        previousNumber = currentNumber;
        currentNumber = previousNumber + prepreviousNumber;
    }
    return currentNumber;
}
