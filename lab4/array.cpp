#include "array.h"
#include "complex.h"
#include <cmath>
#include <algorithm>
#include <iostream>

using namespace std;

TArray::TArray() : elements(nullptr), size(0) {}

TArray::TArray(const TArray& arr) {
    number* newElements = new number[arr.size];
    this->size = arr.size;
    for (unsigned i = 0; i < this->size; i++) {
        newElements[i] = arr.elements[i];
    }
    this->elements = newElements;
}

TArray::TArray(unsigned n) : size(n) {
    if (n < 0) {
        throw invalid_argument("Size cannot be negative");
    }
    elements = new number[size];
    if (elements == nullptr) {
        throw bad_alloc();
    }
    for (int i = 0; i < size; i++) {
        elements[i] = number();
    }
}

TArray::~TArray() {
    if (elements != nullptr)
        delete[] elements;
}

unsigned TArray::getSize() const {
    return size;
}

void TArray::resize(unsigned newSize) {
    if (newSize == size) {
        return;
    }

    number* temp = new number[newSize];
    if (temp == nullptr) {
        throw bad_alloc();
    }
    for (int i = 0; i < newSize; i++) {
        if (i < size) {
            temp[i] = elements[i];
        }
        else {
            temp[i] = number();
        }
    }

    delete[] elements;
    elements = temp;
    size = newSize;
}


void TArray::setElement(unsigned index, number value) {
    elements[index] = value;
}

number TArray::getElement(unsigned index) const {
    return elements[index];
}

TArray& TArray::operator=(const TArray& rvalue) {
    if (this != &rvalue) {
        delete[] elements;

        size = rvalue.size;
        elements = new number[size];
        if (elements == nullptr) {
            throw bad_alloc();
        }

        for (int i = 0; i < size; i++) {
            elements[i] = rvalue.elements[i];
        }
    }
    return *this;
}

std::ostream& operator<< (std::ostream& out, const TArray& arr) {
    for (unsigned i = 0; i < arr.size; i++) {
        out << arr.elements[i] << " ";
    }
    return out;
}
