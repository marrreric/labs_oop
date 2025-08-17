#ifndef POLYNOM_H
#define POLYNOM_H

#include "array.h"
#include "number.h"

class Polynom
{
    int st;
    //number an;
    TArray roots;
    TArray coefficients;

    void computeCoefficients();

public:
    Polynom();
    Polynom(int, number);
    Polynom(number, TArray);


    number evaluate(number) const;

    void resizeRoots(unsigned);

    void printPolynomialForm() const;

    void printCanonicalForm() const;

    int getDegree() const { return st; }
    number getCoefficient(unsigned) const;
    number getRoot(unsigned) const;
    void setRoot(unsigned, number);
    void setCoefficient(number);

    std::string StrC() const;
    std::string StrR() const;


};

#endif // POLYNOM_H
