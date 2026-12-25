//
// Created by lolmi on 10/8/2024.
//

#ifndef COUNTER_H
#define COUNTER_H
#include <string>
class Counter {
    private:
      int number;
    public:
      //constructor
      Counter();
      Counter(int number);
      //getters and setters
      int getNumber() const;
      void setHourNumber(int number);
      void setMinuteNumber(int number);
      void setSecondNumber(int number);
      //operator overload
      //overload for + and - are friend functions, since the left operand is not necessarily an object of the Counter Class and to ensure symmetry
      friend Counter operator+(const Counter& leftCounter, const Counter& rightCounter);
      friend Counter operator -(const Counter& leftCounter, const Counter& rightCounter);
      friend Counter operator+(const Counter& leftCounter, int rightNumber);
      friend Counter operator -(const Counter& leftCounter, int rightNumber);

      //prefix ++ and -- are member function since left operand is an object of the Counter class
      Counter& operator++();
      Counter& operator--();

      //postfix ++ and -- are member functions since it accesses the member variables of a Counter object
       Counter operator++(int);
       Counter operator--(int);

      //overload for += and -= are member functions, lhs is object of class
      Counter& operator+=(int number);
      Counter& operator -=(int number);

      //overload for comparison operators <, >, <=, >=, ==, != are friend functions to ensure symmetry
      friend bool operator<(const Counter& lhs, const Counter& rhs);
      friend bool operator>(const Counter& lhs, const Counter& rhs);
      friend bool operator<=(const Counter& lhs, const Counter& rhs);
      friend bool operator>=(const Counter& lhs, const Counter& rhs);
      friend bool operator==(const Counter& lhs, const Counter& rhs);
      friend bool operator!=(const Counter& lhs, const Counter& rhs);
};
#endif //COUNTER_H
