//
// Created by lolmi on 10/19/2024.
//
#ifndef VECTOR_CPP
#define VECTOR_CPP
//big 3 are copy constructor, overload = operator, and destructor
#include "Vector.h"

template <typename T>
Vector<T>::Vector(){ //empty constructor
  array = new T [1];
  _size = 0; //size is 0 since we use the 0th index
  _capacity = 1;
}

template <typename T>
Vector<T>::Vector(int quantity, T value){ //constructor with array quantity and value
  _size = quantity;
  _capacity = quantity;
  array = new T[_capacity];
  for(int i = 0; i < _size; i++){
    array[i] = value;
  }
}

template <typename T>
Vector<T>::Vector(const std::initializer_list<T>& list){ //Constructor with initializer list
  _size = list.size();
  _capacity = _size;
  array = new T[_capacity];
  int i =0;
  for(T val : list){ //range based for loop for each object in the list
    array[i++] = val;
  }
}

template <typename T>
int Vector<T>::size() const{ //return size of the array
  return _size;
}

template <typename T>
int Vector<T>::capacity() const{ //return capacity of the array
  return _capacity;
}

template <typename T>
bool Vector<T>::empty() const{ //returns whether the array is empty or not
  if(_size == 0){
    return true;
  }
  else{
    return false;
  }
}

template <typename T>
void Vector<T>::push_back(T data){
  if(array == nullptr){ //if array is null
    array = new T[1]; //create a new array of size one
    _size = 0;
    _capacity = 1;
  }
  if(_size == _capacity){ //if array is full
    resize(2 * _capacity); //resize 2*capacity
  }
  array[_size] = data; //add data to array
  _size += 1; //increase the size after adding the data
}

template <typename T>
void Vector<T>::pop_back(){
  if(_size > 0){ //if the size is greater than 0
    _size--; //decreasing the size makes the element inaccessible
    if(_size > 0 && _size <= _capacity/2){ //if the size goes below 1/2 capacity
      resize(0.5 * _capacity); //resize 1/2 capacity
    }
  }
}

template <typename T>
T& Vector<T>::front(){ //return first element of array
  return array[0];
}

template <typename T>
T& Vector<T>::back(){ //return the last element in the array
  return array[_size - 1];
}

template <typename T>
T& Vector<T>::at(int index){ //return element in given index
  if(index >= 0 && index < _size){
    return array[index];
  }
  else{ //throw an exception which is basically an error
    throw std::out_of_range("Index is out of range");
  }
}

template <typename T>
void Vector<T>::resize(int new_capacity){
  T* new_array = new T[new_capacity]; //create a temp dynamic array w/ new size
  for(int i = 0; i < _size; i++){
    new_array[i] = array[i]; //copy old data to new array
  }
  delete [] array; //delete old array
  array = new_array; //point old array to new array
  _capacity = new_capacity;
}

template <typename T>
T& Vector<T>::operator[](unsigned int index){ //returns element at given index
  return array[index];
}

//big 3
//copy constructor
template <typename T>
Vector<T>::Vector(const Vector<T>& otherVector){
  _size = otherVector._size;
  _capacity = otherVector._capacity;
  array = new T[_capacity];
  for(int i = 0; i < _size; i++){
    array[i] = otherVector.array[i];
  }
}

//overloading of the = operator as a member function
template <typename T>
Vector<T>& Vector<T>::operator=(const Vector<T>& otherVector){
  if(this != &otherVector){
    delete[] array;
    _size = otherVector._size;
    _capacity = otherVector._capacity;
    array = new T[_capacity];
    for(int i = 0; i < _size; i++){
      array[i] = otherVector.array[i];
    }
  }
  return *this;
}

//destructor
template <typename T>
Vector<T>::~Vector(){
  delete [] array;
}
#endif