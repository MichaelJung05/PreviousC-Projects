//
// Created by lolmi on 11/5/2024.
//

#ifndef STACK_CPP
#define STACK_CPP
#include "Stack.h"

//constructor with empty linked list
template <typename T>
Stack<T>::Stack() : list(){}

//adding data to top of stack
template <typename T>
void Stack<T>::push(const T& data){
    list.push_front(data);
}

//removing data from top of stack
template <typename T>
void Stack<T>::pop(){
    //if the stack is not empty then remove the top node
    if(!list.empty()){
          list.remove(list.front());
    }
}

//reference to top of stack
template <typename T>
T& Stack<T>::top(){
    return list.front();
}

//constant reference to top of stack
template <typename T>
const T& Stack<T>::top() const{
    return list.front();
}

//size of stack
template <typename T>
int Stack<T>::size() const{
    return list.size();
}

//true if stack is empty
template <typename T>
bool Stack<T>::empty() const{
    return list.empty();
}
#endif