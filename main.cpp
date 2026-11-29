#include "dynamicArray.h"
#include <iostream>

int main() {

    Array<int> arr(15), arr1(15), arr2(15);

    for (int i = 0; i < 15; ++i) {
        arr[i] = i*4;
        arr1[i] = i*2;
    }

    std::cout << arr << "\n" << arr1 << "\n";

    std::cout << "the third element: " << arr[3] << std::endl;

    std::cout << (arr==arr1 ? "arrays are equivalent" : "arrays are different") << std::endl;

    arr += 1;
    std::cout << "addition of a number 1: " << arr << "\n";

    arr+=arr1;
    std::cout << "two arrays addition: " << arr << std::endl;

    for (const auto& i : arr) {
        std::cout << i << ", ";
    }
    std::cout << std::endl;

    for (auto& i : arr2) {
        i = 1;
    }

    std::cout << arr2;
    


    return 0;
}