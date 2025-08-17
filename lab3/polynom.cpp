#include "polynom.h"
#include "array.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Polynom::Polynom() : roots(1, number()), st(0), coefficients(1, number())
{
    coefficients.setElement(0, number{0, 0}); // 0 полином
}

Polynom::Polynom(int degree, number a_n)
    : st(degree), an(a_n), roots(degree, number()), coefficients(degree + 1, number())
{
    cout << "Введите корни полинома (всего " << st << " корней):" << endl;

    for (int i = 0; i < st; ++i) {
        number root;
        cout << "Корень " << (i + 1) << ": ";
        cin >> root;
        roots.setElement(i, root);
    }
    
    computeCoefficients();
}

void Polynom::computeCoefficients() {
    coefficients.setElement(st, an); 

    for (int i = st - 1; i >= 0; --i) {
        number temp = { 0, 0 };
        for (int j = st - 1; j > i; --j) {
            temp = temp + coefficients.getElement(j) * roots.getElement(i);
        }
        coefficients.setElement(i, -temp); 
    }
}


number Polynom::evaluate(number x) const {
    number result = coefficients.getElement(st);
    for (int i = st - 1; i >= 0; --i) {
        result = result * x + coefficients.getElement(i);
    }
    return result;
}

void Polynom::setCoefficient(int deg, number value) {
    if (deg < 0 || deg > st) {
        cout << "Ошибка: степень выходит за пределы полинома." << endl;
        return;
    }
    coefficients.setElement(deg, value);
}

void Polynom::resizeRoots(size_t newSize) {
    roots.resize(newSize);
}

void Polynom::printRoots() const {
    cout << an << " * ";
    for (size_t i = 0; i < roots.getSize(); ++i) {
        cout << "(x - " << roots.getElement(i) << ")";
        if (i < roots.getSize() - 1) {
            cout << " * ";
        }
    }
    cout << endl;
}


