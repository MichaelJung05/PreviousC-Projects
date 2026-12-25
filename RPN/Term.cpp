//
// Created by lolmi on 11/7/2024.
//

#include "Term.h"
	//number constructor
    Term::Term(double val): type(Operand), value(val), operation(0){}
	//operator constructor
    Term::Term(char op) : type(Operator), value(0), operation(op){}

    bool Term::isOperator() const{
		return type==Operator;
    }
    bool Term::isOperand() const{
		return type==Operand;
    }
    double Term::getNumber() const{
		return value;
    }
    char Term::getOperation() const{
		return operation;
    }

    //overloading operators
	//for these functions we return a Term object with the referenced Term object's value with the operation done with the other number's value
    Term Term::operator+(const Term& otherNumber) const{
		return Term(this->value + otherNumber.value);
    }
    Term Term::operator-(const Term& otherNumber) const{
		return Term(this->value - otherNumber.value);

    }
    Term Term::operator*(const Term& otherNumber) const{
		return Term(this->value * otherNumber.value);

    }
    Term Term::operator/(const Term& otherNumber) const{
      if(otherNumber.value == 0){
        throw std::runtime_error("Division by zero");
      }
      else{
        return Term(this->value / otherNumber.value);
      }
    }

	//we overload the << operator in the Term class to output using << in the postfix class
    //if the Term object is an operand we return the number using the getNumber function
    //if the Term object is an operator we return the operator using the getOperator function
    std::ostream& operator<<(std::ostream& out, const Term& term) {
	    if(term.isOperand()){
		    out << term.getNumber();
	    }
    	else if(term.isOperator()) {
    		out << term.getOperation();
    	}
    	return out;
    }
