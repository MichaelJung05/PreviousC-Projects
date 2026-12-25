//
// Created by Michael Jung on 10/28/24.
//
#ifndef LINKEDLIST_CPP
#define LINKEDLIST_CPP
#include "LinkedList.h"

//default constructor to create a LinkedList of any object type without parameters
template <typename T>
LinkedList<T>::LinkedList(){}

template<typename T>
LinkedList<T>::LinkedList(const std::initializer_list<T> &list)
{
      for(auto &item : list)
          push_back(item);
}

template<typename T>
std::ostream& operator<<(std::ostream& out, const LinkedList<T>& list){
    Node<T>* walker = list.head;
    while(walker){
        out << walker->data << " ";
        walker = walker->next;
    }
    return out;
}

template <typename T>
void LinkedList<T>::add_first_node(const T& data){
  head = new Node<T>(data);
  tail = head;
  _size = 1;
}

template <typename T>
void LinkedList<T>::push_front(const T& data){
   if(head == nullptr){ //if the list is empty call add_first_node
     add_first_node(data);
   }
   else{
     //creates new node with data and next pointing to head
     Node<T>* n = new Node<T>(data, head);
     //point head to n
     head = n;
     ++_size;
   }
}

//insert data after first occurance of a data
template <typename T>
void LinkedList<T>::insert_before(const T& target, const T& data){
  if(head == nullptr){
    return;
  }
  if(head->data == target){
    push_front(data);
    return;
  }
  Node<T>* prev = nullptr;
  Node<T>* current = head;

  //Traverse the linked list to find the target node
  while(current && current->data != target){
    prev = current;
    current = current->next;
  }
  //target is found
  if(current){
    Node<T>* n = new Node<T>(data, current);
    prev->next = n;
    ++_size;
  }
  else{
    std::cout << "Data not found";
  }
}
template <typename T>
void LinkedList<T>::insert_after(const T& target, const T& data){
  if(head == nullptr){
    return;
  }
  Node<T>* current = head;

  //traverse through the linked list to find the target node
  while(current && current->data != target){
    current = current->next;
  }
  //target found
  if(current){
    Node<T>* n = new Node<T>(data, current->next);
    current->next = n;

    //update the tail if the data was inserted at the end
    if(current == tail){
      tail = n;
    }
    ++_size;
  }
  else{
    std::cout << "Data not found.\n";
  }
}

template <typename T>
void LinkedList<T>::push_back(const T& data){
  if (head == nullptr){
    add_first_node(data);
  }
  else{
    Node<T>* n = new Node<T>(data);
    tail->next = n;
    tail = n;
    ++_size;
  }
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator+=(const T& data) {
    push_back(data);
    return *this;
}

template <typename T>
void LinkedList<T>::remove(const T& data) {
  if (head == nullptr) return;

  // Special case for head node
  if (head->data == data) {
    Node<T>* temp = head;
    head = head->next;
    delete temp;
    --_size;
    if (head == nullptr) tail = nullptr; // List is now empty
    return;
  }

  // General case for other nodes
  Node<T>* walker = head;
  while (walker->next && walker->next->data != data) {
    walker = walker->next;
  }

  if (walker->next) {
    Node<T>* temp = walker->next;
    walker->next = temp->next;
    if (temp == tail) tail = walker; // Update tail if we removed the last node
    delete temp;
    --_size;
  }
}


template <typename T>
int LinkedList<T>::size() const{
  return _size;
}

template <typename T>
bool LinkedList<T>::empty() const{
  return head == nullptr;
}

/// returns data in head
template <typename T>
T& LinkedList<T>::front(){
  return head->data;
}

//// returns data in tail
template <typename T>
T& LinkedList<T>::back(){
  return tail->data;
}

/// returns data in head
template <typename T>
const T& LinkedList<T>::front() const{
   return head->data;
}

//// returns data in tail
template <typename T>
const T& LinkedList<T>::back() const{
   return tail->data;
}
//accessing the head node
template <typename T>
Node<T>* LinkedList<T>::getHead() const {
  return head;
}

//destructor
template <typename T>
LinkedList<T>::~LinkedList(){
  while(head){
    Node<T>* temp = head;
    head = head->next;
    delete temp;
  }
  tail = nullptr;
  _size = 0;
}

//operator overload
template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList<T>& otherLinkedList){
  if (this != &otherLinkedList){
    //create a temp linked list and set it to the other linked list.
    //then swap the head with the temp's head since the temp linked list doesn't matter.
    LinkedList temp(otherLinkedList);
    std::swap(head, temp.head);
    std::swap(tail, temp.tail);
    std::swap(_size, temp._size);
  }
  return *this; //return dereferenced pointer to object that clls the function
}

//copy constructor
template <typename T>
LinkedList<T>::LinkedList(const LinkedList<T>& otherLinkedList){
  Node<T>* walker = otherLinkedList.head;
  while(walker){
    push_back(walker->data);
    walker = walker->next;
  }
}

#endif