//
// Created by lolmi on 11/7/2024.
//

#ifndef POSTFIX_H
#define POSTFIX_H

#include "LinkedList.h"
#include "Term.h"
#include <sstream> //string stream
#include <string>
#include "Stack.h"
class Postfix {
	private:
          //linkedlist of term objects
          LinkedList<Term> terms;
    public:
      //overload the >> operator to read in a postfix expression
      friend std::istream& operator>>(std::istream& in, Postfix& postfix);
      // overload the << operator to print out postfix/reverse polish notation expression
      friend std::ostream& operator<<(std::ostream& out, const Postfix& postfix);
      LinkedList<Term>& getTerms();
};
#endif //POSTFIX_H
