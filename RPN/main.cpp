#include <iostream>
#include "RPN.h"
#include "Postfix.h"
#include "Term.h"

int main() {
    //Testing the input for a postfix expression
    std::string test = "7 9 + 5 * 40 /";
    //this should result in (7 + 9 ) * 5 / 40 = 2
    //simulating the input stream
    std::stringstream sin(test);

    //Created a postfix object to parse the input
    Postfix p;
    sin >> p;

    //printing the postfix expression
    std::cout << "Postfix/Reverse Polish Notation expression: " << p << "\n";

    //Used an object of the RPN class to evaluate the postfix expression
    RPN rpnObject(p);
    double result = rpnObject.evaluate();
    std::cout << "The expression evaluates to: " << result << "\n";
    return 0;
}
