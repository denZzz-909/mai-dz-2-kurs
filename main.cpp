#include "dynamicArray.h"
#include <iostream>

int main() {

    Array<int> arr(15), arr1(15);

    for (int i = 0; i<15; ++i) { // в 3м задании здесь можно было использовать только сеттер и геттер, я дурашка
        arr[i] = i + 10;
    }

    std::cout << "first array: " << arr << std::endl;

    for (int i = 0; i<15; ++i) {
        arr1[i] = i + 20;
    }

    std::cout << "second array: " << arr1 << std::endl;

    std::cout << "array distance: " << arr.dist(arr1) << std::endl;

    return 0;
}