#ifndef SIN_H
#define SIN_H

#include <cmath>
#include <iostream>
#include"function.h"
#include"polynom.h"


template <class number>
class TFsin : public TFunction<number> {
public:
    TFsin(int degree) : TFunction<number>(degree, calculateDerivatives(degree)) {}

private:
    static TArray<number> calculateDerivatives(int degree) {
        TArray<number> derivatives(degree + 1);
        for (int i = 0; i <= degree; ++i) {
            derivatives[i] = (i % 2 == 0) ? 0 : (i % 4 == 1 ? 1 : -1); // Синус: 0, 1, 0, -1, ...
        }
        return derivatives;
    }
};

#endif // SIN_H
