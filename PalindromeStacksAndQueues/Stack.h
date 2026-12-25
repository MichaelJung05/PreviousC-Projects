//
// Created by lolmi on 11/5/2024.
//
#ifndef STACK_H
#define STACK_H
#include "LinkedList.h"

template <typename T>
class Stack {
    private:
      LinkedList<T> list;
    public:
      Stack();
      void push(const T& data);
      void pop();
      T& top();
      const T& top() const;
      int size() const;
      bool empty() const;
};

#include "Stack.cpp"
#endif //STACK_H
