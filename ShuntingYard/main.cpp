#include <iostream>
#include <string>
#include <cctype>
#include <stack>
#include <queue>

//converts from infix to postfix
std::string infixToPostfix(std::string infix);
//returns the precedence of an operator
int precedence(char operatorCharacter);
//returns whether or not you can push to a stack
bool canPushToStack(std::stack<char>& stack, char c);
//pops stack and pushes to queue when a closing parenthesis is encountered
void handleClosingParenthesis(std::stack<char>& stack, std::string& queue);

int main() {
    std::string expression1 = "4+(5*6)";
    std::string postfix = infixToPostfix(expression1);
    std::cout << "Postfix expression: " << postfix << "\n";
    return 0;
}

//convert 1+(4+6)-(6/2) to postfix
std::string infixToPostfix(std::string infix) {
    std::stack<char> stack;
    std::string queue;
    for(auto &c : infix) {
        //numbers can be added to the stack
        if(isdigit(c))
          queue.push_back(c);
        else if(c == ')') {
            //do something, it should be one function call
            handleClosingParenthesis(stack, queue);
        }
        else if(c == '(') {
            stack.push(c);
        }
        else {
            //handle operators based on their precedence
            while(!canPushToStack(stack, c)) {
                //pop from stack and add to queue should be one function call
                queue.push_back(stack.top());
                stack.pop();
            }
            stack.push(c);
        }
        }
        //pop and push stack to queue
        while(!stack.empty()) {
            queue.push_back(stack.top());
            stack.pop();
        }
        return queue;
    }

//returns the precedence of an operator
int precedence(char operatorCharacter) {
    if(operatorCharacter == '*' || operatorCharacter == '/') {
        return 2;
    }
    if(operatorCharacter == '+' || operatorCharacter == '-') {
        return 1;
    }
        return 0;
}
//returns whether or not you can push to a stack
bool canPushToStack(std::stack<char>& stack, char c) {
    //can push to the stack if it is empty or c is equal to (
    if(stack.empty() || c == '(') {
        return true;
    }
    //can push if the top of the stack is (
    if(stack.top() == '(') {
        return true;
    }
    //if c has higher precedence than the top of the stack, it can be pushed to the stack
    return precedence(c) > precedence(stack.top());
}
//pops stack and pushes to queue when a closing parenthesis is encountered
void handleClosingParenthesis(std::stack<char>& stack, std::string& queue) {
    //pops from the stack to the queue until ( is found
    while(!stack.empty() && stack.top() != '(') {
        queue.push_back(stack.top());
        stack.pop();
    }
    //if ( is found, ( is popped without pushing to the queue
    if(!stack.empty() && stack.top() == '(') {
        stack.pop();
    }
}