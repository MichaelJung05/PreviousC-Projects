//
// Created by Dave R. Smith on 10/28/24.
//

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <initializer_list>
#include "Node.h"
#include <iostream>

template <typename T>
class LinkedList {
private:
    Node<T> *head = nullptr, *tail = nullptr;
    int _size = 0;
    void add_first_node(const T& data);

public:
    //default constructor to create a LinkedList of any object type without parameters
    LinkedList();
    LinkedList(const std::initializer_list<T>& list);

    void push_front(const T& data);
    void push_back(const T& data);
    LinkedList<T>& operator+=(const T& data); //appends data to linked list
    void insert_before(const T& target, const T& data); //insert data before first occurance of a data
    void insert_after(const T& target, const T& data); //insert data after first occurance of a data
    void remove(const T& data); //remove a data
    int size() const;
    bool empty() const;
    T& front();/// returns data in head
    T& back();//// returns data in tail
    const T& front() const;/// returns data in head
    const T& back() const;//// returns data in tail
    Node<T>* getHead() const;

     //destructor
    ~LinkedList();
    //operator overload
     LinkedList<T>& operator=(const LinkedList<T>& otherLinkedList);
    //copy constructor
     LinkedList(const LinkedList<T>& otherLinkedList);

    template<typename U>
    friend std::ostream& operator<<(std::ostream& out,
        const LinkedList<U>& list);
};


#include "LinkedList.cpp"
#endif //LINKEDLIST_H
