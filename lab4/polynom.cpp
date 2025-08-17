#include "polynom.h"
#include "array.h"
#include <iostream>
#include <stdexcept>

using namespace std;

void Polynom::computeCoefficients() {
    TArray coeff(st + 1);
    coeff.setElement(0, coefficients.getElement(0));  // Коэффициент при старшей степени x^N
    number leading = coefficients.getElement(0);
    // Обратное вычисление коэффициентов (от n - 1 до 0)
    for (unsigned i = 1; i <= st; i++) {
        number temp(1, 0);
        for (unsigned j = 0; j < i; j++) {
            temp *= roots.getElement(j);
        }
        coeff.setElement(i, leading * temp);
        leading *= roots.getElement(i - 1) * -1;
    }

    coefficients = coeff;
}

Polynom::Polynom() : st(0), coefficients(1), roots(0) {
    coefficients.setElement(0, number{});  // p(x) = 0
}

Polynom::Polynom(int deg, number coeff) : st(deg), roots(deg), coefficients(deg + 1) {
    std::cout << "Введите корни полинома: " << std::endl;
    number temp;
    for (unsigned i = 0; i < st; ++i) {
        std::cin >> temp;
        roots.setElement(i, temp);
    }
    coefficients.setElement(0, coeff);

    computeCoefficients();
}


Polynom::Polynom(number cf, TArray rts) : st(rts.getSize()), coefficients(rts.getSize() + 1){
    roots = rts;
    coefficients.setElement(0, cf);

    computeCoefficients();

}


number Polynom::evaluate(number x) const {
    number result{};
    for (int i = st; i >= 0; --i) {
        result = result * x + coefficients.getElement(i);
    }
    return result;
}


number Polynom::getCoefficient(unsigned i) const {
    if (i < coefficients.getSize()) {
        return coefficients.getElement(i);
    }
    return number{};
}

number Polynom::getRoot(unsigned index) const {
    if (index < roots.getSize()) {
        return roots.getElement(index);
    }
    return number{};
}

void Polynom::setRoot(unsigned i, number n) {
    if (i >= roots.getSize()) return;
    roots.setElement(i, n);
    computeCoefficients();
}
void Polynom::resizeRoots(unsigned newSize) {
    st = newSize;
    roots.resize(newSize);
    computeCoefficients();
}


void Polynom::printPolynomialForm() const {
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

void Polynom::printCanonicalForm() const {
    for (int i = 0; i < st; i++) {
        number coeff = coefficients.getElement(i);
        std::cout << (coeff >= number{} && i > 0 ? "+" : "") << "(" << coeff << ")" << "x^" << st - i;
    }
    std::cout << (coefficients.getElement(st) >= number{} && st != 0 ? "+" : "") << "(" << coefficients.getElement(st) << ")";
    std::cout << std::endl;
}

/*std::string Polynom::StringRepresentWithCoeff() const {
    std::string out;
    for (int i = 0; i <= st; ++i) {
        number coeff = coefficients.getElement(i);
        out += (coeff >= number{} && i > 0 ? "+" : "");
        out += "(";
        out += coeff.string();
        out += ")x^";
        out += std::to_string(st - i);
    }
    return out;
}*/

std::string Polynom::StrR() const {
    if (st == 0) {
        return "0";
    }
    std::string out;
    //out += "P(x) = ";
    out += coefficients.getElement(0).string();
    out += " * (x - (";
    out += roots.getElement(0).string();
    out += "))";
    for (unsigned i = 1; i < roots.getSize(); ++i) {
        out += " * (x - (";
        out += roots.getElement(i).string();
        out += "))";
    }
    return out;
}
std::string Polynom::StrC() const {
    std::string out;

    for (int i = 0; i <= st; ++i) {
        number coeff = coefficients.getElement(i);

        // Если это не первый член, добавляем знак
        if (i > 0) {
            out += (coeff >= number{} ? "+" : ""); // Добавляем плюс, если коэффициент положительный
        }

        // Добавляем текущий коэффициент
        out += "(";
        out += coeff.string();
        out += ")";
        out += "x^" + std::to_string(st - i); // Добавляем `x^` после текущего коэффициента
    }

    return out;
}




void Polynom::setCoefficient(number n) {
    if (!st) return;
    coefficients.setElement(0, n);
    computeCoefficients();
}

