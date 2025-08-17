#include "array.h"
#include "complex.h"
#include <cmath>
#include <algorithm>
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
            temp[i] = 0; 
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

number TArray::average() const {
    number sum = 0;
    for (int i = 0; i < size; i++) {
        sum = sum + elements[i];
    }
    return sum / size;
}

number TArray::standardDeviation() const {
    number avg = average();
    number sum = 0;
    for (int i = 0; i < size; i++) {
        sum = sum + pow((elements[i] - avg), 2);
    }
    
    return pow((sum / (size - 1)), 0.5);
}

void TArray::sortAscending() {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (elements[j] > elements[j + 1]) {
                number temp = elements[j];
                elements[j] = elements[j + 1];
                elements[j + 1] = temp;
            }
        }
    }
}

void TArray::sortDescending() {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (elements[j] < elements[j + 1]) {
                number temp = elements[j];
                elements[j] = elements[j + 1];
                elements[j + 1] = temp;
            }
        }
    }
}
