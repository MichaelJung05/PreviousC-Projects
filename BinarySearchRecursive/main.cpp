#include <iostream>

void BinarySearch(int arr[], int firstIndex, int size, int target, bool& found, int& location) {
    if(size == 0) {
        found = false;
        location = -1;
        return;
    }
    else {
        int middleIndex = (firstIndex + (firstIndex + size - 1)) / 2;
        //middle is target
        if(arr[middleIndex] == target) {
            found = true;
            location = middleIndex;
            return;
        }
        //middle is less than target, search right half of array
        else if(arr[middleIndex] < target){
            int shiftedFirstIndex = middleIndex + 1;
            int halvedSize = (firstIndex + size - 1) - shiftedFirstIndex + 1;
            BinarySearch(arr, shiftedFirstIndex, halvedSize, target, found, location);
        }
        //middle is greater than target, search left half of array
        else if(arr[middleIndex] > target) {
            int shiftedFirstIndex = firstIndex;
            int halvedSize = middleIndex - firstIndex;
            BinarySearch(arr, shiftedFirstIndex, halvedSize, target, found, location);
        }
    }
}


int main() {
    //index    0,1,2,3,4,5,6,7
    //array is 3,4,5,6,7,9,10,12
    bool found = false;
    int location;
    int array[] = {3,4,5,6,7,9,10,12};

    for(int i = 0; i < 7; i++) {
        std::cout << "Index " << i << " has value " << array[i] << "\n";
    }
    std::cout << "\n";

    //case where the target is in middle
    BinarySearch(array, 0, 8, 7, found, location);
    std::cout << "7 found: " << std::boolalpha << found << "\n";
    std::cout << "Index of 7: " << location << "\n\n";

    //case where the target is not in array
    bool found2 = false;
    int location2;
    BinarySearch(array, 0, 8, 100, found2, location2);
    std::cout << "100 found: " << std::boolalpha <<found2 << "\n";
    std::cout << "Index of 100: " << location2 << "\n\n";

    //case where the target is it in the right half of the array
    bool found3 = false;
    int location3;
    BinarySearch(array, 0, 8, 9, found3, location3);
    std::cout << "9 found: " << std::boolalpha << found3 << "\n";
    std::cout << "Index of 9: " << location3 << "\n\n";

    //case where the target is it in the left half of the array
    bool found4 = false;
    int location4;
    BinarySearch(array, 0, 8, 3, found4, location4);
    std::cout << "3 found: " << std::boolalpha << found4 << "\n";
    std::cout << "Index of 3: " << location4 << "\n\n";
    return 0;
}
