//
// Created by lolmi on 11/7/2024.
//
#ifndef TERM_H
#define TERM_H
#include <iostream>
#include <string>

class Term {
	public:
          //created an enum to have an Operand and Operator data type
          enum Type {Operand, Operator};
    private:
      Type type; //data type called type
      double value; //double value for numbers
      char operation; //char operation for operators
    public:
        //number constructor
        Term(double val);
        //operator constructor
        Term(char op);
        bool isOperator() const;
        bool isOperand() const;
        double getNumber() const;
        char getOperation() const;

        //overloading operators
        Term operator+(const Term& otherNumber) const;
        Term operator-(const Term& otherNumber) const;
        Term operator*(const Term& otherNumber) const;
        Term operator/(const Term& otherNumber) const;
        //overload the << operator to output using << in the postfix class
        friend std::ostream& operator<<(std::ostream& out, const Term& term);
};
#endif //TERM_H
