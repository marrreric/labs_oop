#include "complex.h"
#include <cmath>

complex::complex()
{

}

complex::complex(const int& r)
{
	re = r;
	im = 0;
}


/*complex complex::operator=(const complex& c)
{
	if (this != &c) {
		re = c.re;
		im = c.im;
	}
	return *this;
}*/

complex complex::operator+(complex c)
{
	complex t;
	t.re = (re + c.re);
	t.im = (im + c.im);
	return t;
}

complex complex::operator-(complex c)
{
	complex t;
	t.re = (re - c.re);
	t.im = (im - c.im);
	return t;
}

complex complex::operator/(complex c)
{
	complex t;
	double d = c.re * c.re + c.im * c.im;
	t.re = (re * c.re + im * c.im) / d;
	t.im = (im * c.re - re * c.im) / d;

	return t;
}




bool complex::operator>(complex c)
{
	return (re > c.re) && (im > c.im);
}

bool complex::operator<(complex c)
{
	return (re < c.re) && (im < c.im);
}

complex pow(complex c, double exponent){
	complex t;
	
	double r = sqrt(c.re * c.re + c.im * c.im); 
	double theta = atan2(c.im, c.re);

	
	double r_pow = pow(r, exponent);
	double theta_pow = theta * exponent;

	t.re = r_pow * cos(theta_pow);
	t.im = r_pow * sin(theta_pow);

	return t;
}


ostream& operator<<(ostream& os, complex c)
{
	os << c.re << "+" << c.im << "i";
	return os;
}

istream& operator>>(istream& is, complex& c)
{
	is >> c.re >> c.im;
	return is;
}
