//
// Created by lolmi on 4/22/2025.
//
#ifndef HEAP_CPP
#define HEAP_CPP
#include "Heap.h"

template<typename T>
const int Heap<T>::getParentIndex(int childIndex) {
    return (childIndex - 1)/2;
}

template<typename T>
const int Heap<T>::getLeftChildIndex(int parentIndex) {
    return (2 * parentIndex) + 1;
}

template<typename T>
const int Heap<T>::getRightChildIndex(int parentIndex) {
    return (2 * parentIndex) + 2;
}

template<typename T>
const int Heap<T>::getMaxChildIndex(int parentIndex) {
    const int LCI = getLeftChildIndex(parentIndex);
    const int RCI = getRightChildIndex(parentIndex);
    const int sizeOfHeap = getSize();

    if(LCI >= sizeOfHeap){
        return parentIndex;
    }
    if(RCI >= sizeOfHeap){
        return LCI;
    }
    else if(heap[LCI] > heap[RCI]) {
        return LCI;
    }
    else {
        return RCI;
    }
}

template<typename T>
void Heap<T>::reheapifyUp(int childIndex) {
    //base cases
    int parentIndex = getParentIndex(childIndex);
    if(childIndex == 0){
        return;
    }
    //max heap
    if(heap[childIndex] <= heap[parentIndex])
        return;
    else {
        std::swap(heap[childIndex], heap[parentIndex]);
        reheapifyUp(parentIndex);
    }
}

template<typename T>
void Heap<T>::reheapifyDown(int parentIndex) {
    int indexOfFattestChild = getMaxChildIndex(parentIndex);
    //base cases
    //LCI > sizeofheap, no more indexes to go down
    if(indexOfFattestChild == parentIndex){
        return;
    }
    //max heap
    if(heap[parentIndex] < heap[indexOfFattestChild]) {
        std::swap(heap[indexOfFattestChild], heap[parentIndex]);
        reheapifyDown(indexOfFattestChild);
    }
}

template<typename T>
void Heap<T>::push(T data) {
    heap.push_back(data);
    reheapifyUp(heap.size() - 1);
}

template<typename T>
void Heap<T>::pop() {
    if(heap.empty()) {
        throw std::runtime_error("Empty vector");
    }
    std::swap(heap[0], heap[heap.size() -1]);
    heap.pop_back();
    if(!heap.empty()) {
        reheapifyDown(0);
    }
}

template<typename T>
T Heap<T>::top() {
    if(heap.empty()) {
        throw std::runtime_error("Empty vector");
    }
    return heap[0];
}

template<typename T>
bool Heap<T>::isEmpty() {
    if(heap.empty()) {
        return true;
    }
    else {
        return false;
    }
}

template<typename T>
const int Heap<T>::getSize() {
    return heap.size();
}

template <typename T>
void Heap<T>::print() {
    for (const T& i : heap) {
        std::cout << i << " ";
    }
    std::cout << "\n";
}


//optional, don't need to study
template <typename T>
void Heap<T>::remove(T data){
    if(heap.empty()) {
        throw std::runtime_error("Empty vector");
    }
    int index = -1;
    for(int i = 0; i < getSize(); ++i){
        if(heap[i] == data){
            index = i;
            break;
        }
    }
    if(index == -1){
        return;
    }
    std::swap(heap[index], heap[heap.size() -1]);
    heap.pop_back();

    if(index < getSize()){
        int parentIndex = getParentIndex(index);
        if(index != 0 && heap[index] > heap[parentIndex]){
            reheapifyUp(index);
        }
        else{
            reheapifyDown(index);
        }
    }
}
#endif