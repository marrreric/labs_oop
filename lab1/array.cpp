#include "array.h"
#include <iostream>
using namespace std;

TArray::TArray()
{
    elements = 0;
    size = 0;
}


TArray::TArray(int n, number value)
{
    size = n;
    elements = new number[size];
    for (int i = 0; i < size; i++) {
        elements[i] = value;
    }
}

TArray::~TArray() {
    delete[] elements;
}

int TArray::getSize() const {
    return size;
}

void TArray::input() {
    for (int i = 0; i < size; i++) {
        std::cin >> elements[i];
    }
}
