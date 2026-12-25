//
// Created by lolmi on 10/19/2024.
//

#ifndef VECTOR_H
#define VECTOR_H
#include <vector>
#include "stdexcept"
#include <initializer_list>

template <typename T>
class Vector
{
private:
    T* array = nullptr;
    int _size = 0;
    int _capacity = 0;
public:
    Vector();
    Vector(int quantity, T value);
    Vector(const std::initializer_list<T>& list); //ex. {1,2,3,4,5}

    int size() const;
    int capacity() const;
    bool empty() const;
    void push_back(T data);
    void pop_back();
    T& front();
    T& back();
    T& at(int index);
    void resize(int new_capacity);
    T& operator[](unsigned int index);

    // big 3 are the copy constructor, overloading of the = operator, and destructor
     Vector(const Vector<T>& otherVector);
     Vector& operator=(const Vector<T>& otherVector);
     ~Vector();
};
#include "Vector.cpp"
#endif //VECTOR_H
