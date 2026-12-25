//
// Created by lolmi on 11/4/2024.
//

#ifndef QUEUE_H
#define QUEUE_H
#include "LinkedList.h"

template <typename T>
class Queue : public LinkedList<T>{
public:
  //add to back of queue
  void pushBack(const T& data){
    this-> push_back(data);
  }

  //remove from front of queue
  void pop(){
    if (!this->empty()){
      this->remove(this->front());
    }
  }

  T& front(){
    return LinkedList<T>::front();
  }

  const T& front() const{
    return LinkedList<T>::front();
  }

  using LinkedList<T>::size;
  using LinkedList<T>::empty;
};


#include "LinkedList.h"
#endif //QUEUE_H
