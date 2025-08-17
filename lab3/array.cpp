#include "array.h"
#include "complex.h"
#include <cmath>
#include <algorithm>
#include <iostream>

using namespace std;

TArray::TArray() : elements(nullptr), size(0) {}

TArray::TArray(int n, number value) : size(n) {
    elements = new number[size]; 
    for (int i = 0; i < size; i++) {
        elements[i] = value;
    }
}

TArray::TArray(int n) : size(n) {
    elements = new number[size];
    for (int i = 0; i < size; i++) {
        elements[i] = number();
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
        cout << "¬ведите корень #" << (i + 1) << ": ";
        cin >> elements[i]; 
    }
}



void TArray::resize(int newSize) {
    if (newSize == size) {
        return; 
    }

    number* temp = new number[newSize]; 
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

void TArray::output() const {
    for (int i = 0; i < size; i++) {
        cout << elements[i] << " "; 
    }
    cout << endl;
}

void TArray::setElement(int index, number value) {
    if (index < size) {
        elements[index] = value; 
    }
}

number TArray::getElement(int index) const {
    if (index < 0 || index >= size) {
        throw out_of_range("Index out of range"); 
    }
    return elements[index];
}

TArray& TArray::operator=(const TArray& rvalue)
{
    if (this != &rvalue) { 
        delete[] elements; 

        size = rvalue.size;
        elements = new number[size]; 

        for (int i = 0; i < size; i++) {
            elements[i] = rvalue.elements[i];
        }
    }
    return *this;
}

number& TArray::operator[](int index)
{
    if (index < 0 || index >= size) {
        throw out_of_range("Index out of range");
    }
    return elements[index];
}

const number& TArray::operator[](int index) const
{
    if (index < 0 || index >= size) {
        throw out_of_range("Index out of range");
    }
    return elements[index];
}

