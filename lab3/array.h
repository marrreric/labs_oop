#pragma once
#include "number.h"

class TArray {
private:
    number* elements;
    int size;

public:

    TArray(); 
    TArray(int n, number value);
    TArray(int n);
    ~TArray();

    int getSize() const;
    void input(); 
    void resize(int newSize); 
    void output() const; 
    number& operator[](int index); 
    const number& operator[](int index) const; 
    void setElement(int index, number value); 
    number getElement(int index) const; 

    TArray& operator=(const TArray& rvalue);
};