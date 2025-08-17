#pragma once
#include "array.h" 
#include "complex.h" 

class Polynom {
private:
    int st;
    number an;
    TArray roots;
    TArray coefficients;

    void computeCoefficients();

public:
    Polynom();
    Polynom(int degree, number a_n);
    number evaluate(number x) const;
    void setCoefficient(int deg, number value);
    void resizeRoots(size_t newSize);
    void printRoots() const;
};

