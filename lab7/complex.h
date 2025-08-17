#pragma once
#include <iostream>
#include <math.h>
#include <sstream>
#include <string>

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
    //friend std::istream& operator>> (std::istream&, Complex&);
    friend std::ostream& operator<<(std::ostream&, complex);
    friend std::istream& operator>>(std::istream&, complex& );

    friend complex& operator*= (complex&, const complex&);
    friend complex& operator+= (complex&, const complex&);
    friend complex& operator/= (complex&, const unsigned int);

    std::string string() const;


};


