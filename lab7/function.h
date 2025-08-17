#ifndef FUNCTION_H
#define FUNCTION_H
#include "polynom.h"
#include "array.h"


template <class number>
class TFunction : public Polynom<number> {
private:
    TArray<number> derivativeValues;

public:
    TFunction(int degree, TArray<number> derivativeValues)
        : Polynom<number>(degree), derivativeValues(derivativeValues) {
        this->coefficients.resize(degree + 1);
        for (int i = 0; i <= degree; ++i) {
            this->coefficients[i] = derivativeValues[i] / factorial(i);
        }
    }

private:
    int factorial(int n) {
        int result = 1;
        for (int i = 2; i <= n; ++i) {
            result *= i;
        }
        return result;
    }
};


#endif // FUNCTION_H
