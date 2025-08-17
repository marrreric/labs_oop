#ifndef TARRAY_H
#define TARRAY_H

#include "number.h"

class TArray {
private:
    number* elements;
    int size;

public:

    TArray();
    TArray(int n, number value);
    ~TArray();
    int getSize() const;
    void resize(int newSize);
    void input();
    void output() const;
    void setElement(int index, number value);
    double average() const;
    double standardDeviation() const;
    void sortAscending();
    void sortDescending();
};
#endif // TARRAY_H
