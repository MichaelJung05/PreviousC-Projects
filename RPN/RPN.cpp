//
// Created by lolmi on 11/7/2024.
//

#include "RPN.h"
#include <stdexcept>

//constructor for RPN object is explicit in order to avoid implicit conversions.
//We don't want an RPN object to be a postfix object
RPN::RPN(const Postfix& postfixExpression) : postfixExpression(postfixExpression) {}

//Algorithm for evaluating expressions in postfix/reverse polish notation
double RPN::evaluate() {
  Stack<double> stack;

  //linked list of terms
  LinkedList<Term>& terms = postfixExpression.getTerms();
  //pointer that points to the head of the linked list
  Node<Term>* current = terms.getHead();

  while (current) { //while current is not nullptr
    //create a Term object using current's data
    Term term = current->data;

    //push numbers to the stack
    //if we run into an operator we take out the two numbers from the stack to evaluate. The first number we
    //take out will be on the left hand side of the operator. If the stack's size is less than 2, the expression is invalid.
    if (term.isOperand()) {
      stack.push(term.getNumber());
    }
    else if (term.isOperator()) {
      if (stack.size() < 2) {
        throw std::runtime_error("Invalid expression");
      }

      double operand2 = stack.top();
      stack.pop();
      double operand1 = stack.top();
      stack.pop();

      //we evaluate the result and push it to the stack
      //then move the pointer to the next Term object in the linked list
      double result;
      switch (term.getOperation()) {
        case '+':
          result = operand1 + operand2;
        break;
        case '-':
          result = operand1 - operand2;
        break;
        case '*':
          result = operand1 * operand2;
        break;
        case '/':
          if (operand2 == 0) {
            throw std::runtime_error("Division by zero");
          }
        result = operand1 / operand2;
        break;
        default:
          throw std::runtime_error("Unknown operator");
      }
      stack.push(result);
    }
    current = current->next;
  }

  //if the stack's size is not equal to 1 after the algorithm the expression is invalid
  if (stack.size() != 1) {
    throw std::runtime_error("Invalid postfix expression");
  }

  //return the top of the stack after running all the evaluations
  //This is the result of the evaluation
  return stack.top();
}
