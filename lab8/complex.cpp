#include "complex.h"
#include <cmath>
#include <iostream>

complex::complex() : re(0), im(0) {}

complex::complex(int r) : re(static_cast<double>(r)), im(0) {}

complex::complex(double r, double i) : re(r), im(i) {}

complex complex::operator+(const complex& c) const {
    return complex(re + c.re, im + c.im);
}

complex complex::operator-(const complex& c) const {
    return complex(re - c.re, im - c.im);
}

complex complex::operator*(const complex& c) const {
    return complex(re * c.re - im * c.im, re * c.im + im * c.re);
}

complex complex::operator/(const complex& c) const {
    double d = c.re * c.re + c.im * c.im;
    if (d == 0) {
        throw std::runtime_error("Division by zero");
    }
    return complex((re * c.re + im * c.im) / d, (im * c.re - re * c.im) / d);
}

complex complex::operator-() const {
    return complex(-re, -im);
}

bool complex::operator>(const complex& c) const {
    return (re > c.re) || (re == c.re && im > c.im);
}

bool complex::operator<(const complex& c) const {
    return (re < c.re) || (re == c.re && im < c.im);
}

bool complex::operator>=(const complex& c) const {
    return (*this > c || *this == c);
}

bool complex::operator==(const complex& c) const {
    return (re == c.re && im == c.im);
}

bool complex::operator!=(const complex& c) const {
    return !(*this == c);
}

complex pow(const complex& c, double exponent) {
    double r = sqrt(c.re * c.re + c.im * c.im);
    double theta = atan2(c.im, c.re);

    double r_pow = std::pow(r, exponent);
    double theta_pow = theta * exponent;

    return complex(r_pow * cos(theta_pow), r_pow * sin(theta_pow));
}

std::ostream& operator<<(std::ostream& os, complex c)
{
    os << c.re << (c.im >= 0 ? " + " : " - ") << fabs(c.im) << "i";
    return os;
}

std::istream& operator>>(std::istream& is, complex& c)
{
    is >> c.re >> c.im;
    return is;
}

complex& operator+= (complex& l, const complex& r) {
    l.im += r.im;
    l.re += r.re;
    return l;
}

complex& operator*= (complex& l, const complex& r) {
    l = l * r;
    return l;
}

complex& operator/= (complex& l, const unsigned int n) {
    l.im /= n;
    l.re /= n;
    return l;
}


complex::complex(std::string str) {
    std::stringstream ss(str);
    ss >> re;
    ss >> im;
}
std::string complex::string() const {
    std::string out, buf;
    std::stringstream ss;
    ss << re;
    ss >> buf;
    out += buf;
    out += (im >= 0 ? "+" : "");
    ss.clear();
    ss << im;
    ss >> buf;
    out += buf;
    out += "i";
    return out;
}


