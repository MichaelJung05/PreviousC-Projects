//
// Created by lolmi on 10/8/2024.
//

#include "Counter.h"

#include <set>
//constructor
    Counter::Counter(): Counter(0){}

    Counter::Counter(int number) {
        setHourNumber(number);
    }
    //getters and setters
    int Counter::getNumber() const{
        return number;
    }
    void Counter::setHourNumber(int number) {
        if(number < 0) {
            Counter::number = 0;
        } else if(number > 23) {
            Counter::number = 23;
        } else {
            Counter::number = number;
        }
    }

    void Counter::setMinuteNumber(int number) {
        if(number < 0) {
            Counter::number = 0;
        } else if(number > 59) {
            Counter::number = 59;
        } else {
            Counter::number = number;
        }
    }
    //operator overload
    //overload for + and - are friend functions, since the left operand is not necessarily an object of the Counter Class
    Counter operator+(const Counter& leftCounter, const Counter& rightCounter){
        return Counter(leftCounter.number + rightCounter.number);
    }
    Counter operator -(const Counter& leftCounter, const Counter& rightCounter){
        return Counter(leftCounter.number - rightCounter.number);
    }
    Counter operator+(const Counter& leftCounter, int rightNumber) {
        return Counter(leftCounter.number + rightNumber);
    }
    Counter operator -(const Counter& leftCounter, int rightNumber) {
        return Counter(leftCounter.number - rightNumber);
    }

    //prefix ++ and -- are friend function since left operand is not an object of the Counter class
    Counter& Counter::operator++(){
        ++number;
        return *this;
    }
    Counter& Counter::operator--(){
        --number;
        return *this;
    }

    //postfix ++ and -- are member functions since the left operand is an object of the Counter class
    Counter Counter::operator++(int){
        Counter temp = *this;
        ++(*this);
        return temp;
    }
    Counter Counter::operator--(int){
        Counter temp = *this;
        --(*this);
        return temp;
    }

    //overload for += and -= are member functions since the left operand is an object of the Counter class
    Counter& Counter::operator+=(int number){
        Counter::number += number;
        return *this;
    }
    Counter& Counter::operator -=(int number){
        Counter::number -= number;
        return *this;
    }
bool operator<(const Counter& lhs, const Counter& rhs) {
        return lhs.number < rhs.number;
    }
bool operator>(const Counter& lhs, const Counter& rhs) {
        return lhs.number > rhs.number;
    }
bool operator<=(const Counter& lhs, const Counter& rhs) {
        return lhs.number <= rhs.number;
    }
bool operator>=(const Counter& lhs, const Counter& rhs) {
        return lhs.number >= rhs.number;
    }
bool operator==(const Counter& lhs, const Counter& rhs) {
        return lhs.number == rhs.number;
    }
bool operator!=(const Counter& lhs, const Counter& rhs) {
        return lhs.number != rhs.number;
    }