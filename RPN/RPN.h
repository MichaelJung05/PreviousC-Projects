//
// Created by lolmi on 11/7/2024.
//

#ifndef RPN_H
#define RPN_H

#include "Postfix.h"
#include "Stack.h"

class RPN {
    private:
	    //Postfix object that is used for evaluation
    	Postfix postfixExpression;
	public:
	   //constructor for RPN object is explicit in order to avoid implicit conversions.
	   //We don't want an RPN object to be a postfix object
       explicit RPN(const Postfix& postfixExpression);
	   //Algorithm for evaluation expressions in postfix/reverse polish notation
       double evaluate();
};
#endif //RPN_H
