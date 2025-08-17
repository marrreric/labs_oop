#ifndef SI_H
#define SI_H

#include <cmath>
#include <iostream>
#include"function.h"

template <class number>
class TFSi : public TFunction<number> {
public:
    TFSi(int degree) : TFunction<number>(degree, calculateDerivatives(degree)) {}

private:

    static TArray<number> calculateDerivatives(int degree) {
        TArray<number> derivatives(degree + 1);
        for (int n = 0; n <= degree; ++n) {
            derivatives[n] = (n == 0) ? 0 : (n % 2 == 1 ? -1 : 0);
        }
        return derivatives;
    }
};




#endif // SI_H
