#ifndef POLYNOM_H
#define POLYNOM_H

#include <string>
#include <sstream>
#include <iostream>
#include "array.h"
#include "number.h"
using namespace std;


template <class number>
class Polynom {
private:
    int st;
    TArray<number> roots;
    //TArray<number> coefficients;
    void computeCoefficients();

public:
    Polynom();
    Polynom(int, number);
    Polynom(number, TArray<number>);

    Polynom(int);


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
protected:
    TArray<number> coefficients;

};

template<class number>
void Polynom<number>::computeCoefficients() {
    TArray<number> coeff(st + 1);
    coeff.setElement(0, coefficients.getElement(0));  // Коэффициент при старшей степени x^N
    number leading = coefficients.getElement(0);
    // Обратное вычисление коэффициентов (от n - 1 до 0)
    for (unsigned i = 1; i <= st; i++) {
        number temp(1.0);
        for (unsigned j = 0; j < i; j++) {
            temp *= roots.getElement(j);
        }
        coeff.setElement(i, leading * temp);
        leading *= roots.getElement(i - 1) * -1;
    }

    coefficients = coeff;
}

template<class number>
Polynom<number>::Polynom() : st(0), coefficients(1), roots(0) {
    coefficients.setElement(0, number{});  // p(x) = 0
}

template<class number>
Polynom<number>::Polynom(int deg, number coeff) : st(deg), roots(deg), coefficients(deg + 1) {
    std::cout << "Введите корни полинома: " << std::endl;
    number temp;
    for (unsigned i = 0; i < st; ++i) {
        std::cin >> temp;
        roots.setElement(i, temp);
    }
    coefficients.setElement(0, coeff);

    computeCoefficients();
}

template<class number>
Polynom<number>::Polynom(number cf, TArray<number> rts) : st(rts.getSize()), coefficients(rts.getSize() + 1){
    roots = rts;
    coefficients.setElement(0, cf);

    computeCoefficients();

}
template<class number>
Polynom<number>::Polynom(int n) : st(n), roots(0), coefficients(n + 1) {
    coefficients.setElement(n, number{1}); // Коэффициент при x^n равен 1
    for (int i = 0; i < n; ++i) {
        coefficients.setElement(i, number{0}); // Остальные коэффициенты равны 0
    }
}

template<class number>
number Polynom<number>::evaluate(number x) const {
    number result{};
    for (int i = st; i >= 0; --i) {
        result = result * x + coefficients.getElement(i);
    }
    return result;
}

template<class number>
number Polynom<number>::getCoefficient(unsigned i) const {
    if (i < coefficients.getSize()) {
        return coefficients.getElement(i);
    }
    return number{};
}

template<class number>
number Polynom<number>::getRoot(unsigned index) const {
    if (index < roots.getSize()) {
        return roots.getElement(index);
    }
    return number{};
}

template<class number>
void Polynom<number>::setRoot(unsigned i, number n) {
    if (i >= roots.getSize()) return;
    roots.setElement(i, n);
    computeCoefficients();
}

template<class number>
void Polynom<number>::resizeRoots(unsigned newSize) {
    st = newSize;
    roots.resize(newSize);
    computeCoefficients();
}

template<class number>
void Polynom<number>::printPolynomialForm() const {
    if (st == 0) {
        std::cout << "0" << std::endl;
        return;
    }

    std::cout << coefficients.getElement(0) << " * (x - (" << roots.getElement(0) << "))";
    for (unsigned i = 1; i < roots.getSize(); ++i) {
        std::cout << " * (x - (" << roots.getElement(i) << "))";
    }
    std::cout << std::endl;
}

template<class number>
void Polynom<number>::printCanonicalForm() const {
    for (int i = 0; i < st; i++) {
        number coeff = coefficients.getElement(i);
        std::cout << (coeff >= number{} && i > 0 ? "+" : "") << "(" << coeff << ")" << "x^" << st - i;
    }
    std::cout << (coefficients.getElement(st) >= number{} && st != 0 ? "+" : "") << "(" << coefficients.getElement(st) << ")";
    std::cout << std::endl;
}


template<class number>
std::string Polynom<number>::StrR() const {
    if (st == 0) {
        return "0";
    }
    std::string out;
    //out += "P(x) = ";
    out += String(coefficients.getElement(0));
    out += " * (x - (";
    out += String(roots.getElement(0));
    out += "))";
    for (unsigned i = 1; i < roots.getSize(); ++i) {
        out += " * (x - (";
        out += String(roots.getElement(i));
        out += "))";
    }
    return out;
}

template<class number>
std::string Polynom<number>::StrC() const {
    std::string out;

    for (int i = 0; i <= st; ++i) {
        number coeff = coefficients.getElement(i);

        // Если это не первый член, добавляем знак
        if (i > 0) {
            out += (coeff >= number{} ? "+" : ""); // Добавляем плюс, если коэффициент положительный
        }

        // Добавляем текущий коэффициент
        out += "(";
        out += String(coeff);
        out += ")";
        out += "x^" + std::to_string(st - i); // Добавляем x^ после текущего коэффициента
    }

    return out;
}


template<class number>
void Polynom<number>::setCoefficient(number n) {
    if (!st) return;
    coefficients.setElement(0, n);
    computeCoefficients();
}

#endif // POLYNOM_H

