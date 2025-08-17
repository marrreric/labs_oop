#ifndef COMPLEX_H
#define COMPLEX_H
#include <iostream>
#include <cmath>
#include <QString>
#include <sstream>
#include <string>
using namespace std;

class complex {
    double re, im;

public:
    complex();
    complex(int);
    complex(double, double);

    complex(std::string);

    complex operator+(const complex&) const;
    complex operator-(const complex&) const;
    complex operator/(const complex&) const;
    complex operator*(const complex&) const;
    complex operator-() const;

    bool operator>(const complex&) const;
    bool operator<(const complex&) const;
    bool operator>=(const complex&) const;
    bool operator==(const complex&) const;
    bool operator!=(const complex&) const;

    friend complex pow(const complex&, double);

    friend std::ostream& operator<<(ostream&, complex);
    friend std::istream& operator>>(istream&, complex& );

    friend complex& operator*= (complex&, const complex&);
    friend complex& operator+= (complex&, const complex&);
    friend complex& operator/= (complex&, const unsigned int);

    std::string string() const;

};
#endif
