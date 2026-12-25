//
// Created by lolmi on 11/7/2024.
//

#include "Postfix.h"
    //Postfix p("35+");
    //cout << p -> 35+
    //cin >> p;

      //overload the >> operator to read in a postfix expression
      std::istream& operator>>(std::istream& in, Postfix& postfix){
        std::string input;
        std::getline(in, input);
        std::stringstream ss(input); //using string stream to parse the input
        std::string term;

        //while the stringstream keeps taking in a string term
        while(ss >> term){
          if(isdigit(term[0]) || (term[0] == '-' && term.size() > 1)){
            postfix.terms.push_back(Term(std::stod(term)));
          }
          else if(term.size() == 1 && std::string("+-*/").find(term[0]) != std::string::npos){
            postfix.terms.push_back(Term(term[0]));
          }
        }
        return in;
      }
      // overload the << operator to print out postfix/reverse polish notation expression
      std::ostream& operator<<(std::ostream& out, const Postfix& postfix){
        //create a point to the head of the linked list
        Node<Term>* current = postfix.terms.getHead();
        //while current is not nullptr, output the data and move on to the next node
        while(current != nullptr) {
          out << current->data << " ";
          current = current->next;
        }
        //return the ostream object
        return out;
      }

      LinkedList<Term>& Postfix::getTerms(){
		return terms;
      }