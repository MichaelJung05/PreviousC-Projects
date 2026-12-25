//
// Created by Dave R. Smith on 10/28/24.
//

#ifndef NODE_H
#define NODE_H
template <typename T>
struct Node
{
    T data;
    Node<T>* next;
    Node(const T& data, Node<T>* next = nullptr) : data(data), next(next) {}
};
#endif //NODE_H
