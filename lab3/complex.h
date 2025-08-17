#pragma once
#include <iostream>
#include <cmath> 
using namespace std;

class complex
{
	double re, im;

public:
	complex();
	//complex(const int&);
	complex(double r, double i);

	complex operator+ (complex);
	complex operator- (complex);
	complex operator/ (complex);
	complex operator* (complex);
	complex operator-() const;
		
	bool operator> (complex);
	bool operator< (complex);
	
	bool operator>=(complex);
	
	friend complex pow(complex, double);
	 

	friend ostream& operator<<(ostream&, complex);
	friend istream& operator>>(istream&, complex&);

	

};

