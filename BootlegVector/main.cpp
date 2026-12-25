#include <iostream>
#include "Vector.h"
int main() {
    Vector<int> v1;
    Vector<int> v2 = {15,4,32, 1, 100};
    v1.push_back(100);
    v1.push_back(101);
    v1.push_back(102);
    std::cout << "Vector 1 size: " << v1.size() << std::endl;
    std::cout << "Vector 1 capacity: " << v1.capacity() << std::endl;
    std::cout << "Vector 1 front: " << v1.front() << std::endl;
    std::cout << "Vector 1 back: " << v1.back() << std::endl;
    std::cout << "Vector 1 at index 1: " << v1.at(1) << std::endl;

    v1.pop_back();
    std::cout << "Size of vector 1 after pop_back: " << v1.size() << std::endl;
    std::cout << "Capacity of vector 1 size: " << v1.capacity() << std::endl;

    v1 = v2;
    std::cout<<"Size of v1 after assigning v2 to v1: " << v1.size() << std::endl;
    std::cout<<"Front of v1: " << v1.front() << std::endl;
    std::cout<<"Back of v1: " << v1.back() << std::endl;

    //calling destructor
    v1.~Vector();


    return 0;
}
