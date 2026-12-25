//
// Created by lolmi on 4/22/2025.
//
#ifndef HEAP_H
#define HEAP_H
#include <vector>
#include <iostream>

template <typename T>
class Heap {
    private:
        //vector based implementation
        std::vector<T> heap;
    public:
        const int getParentIndex(int childIndex);
        const int getLeftChildIndex(int parentIndex);
        const int getRightChildIndex(int parentIndex);
        const int getMaxChildIndex(int parentIndex);

        //corrects the tree upwards, starting from the bottom (leaf nodes). Used for push
        void reheapifyUp(int childIndex);
        //corrects the tree downwards, starting from the top (root node). Used for pop
        void reheapifyDown(int parentIndex);
        void push(T data);

        //removes the root node from the Heap
        void pop();
        //remove a specific item from the Heap
        void remove(T data);

        //similar to peek
        T top();
        bool isEmpty();
        const int getSize();

        void print();
};

#include "Heap.cpp"
#endif //HEAP_H
