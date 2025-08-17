#pragma once
#include <iostream>
using namespace std;

class complex
{
	double re, im;

public:
	complex();
	complex(const int&);
	//complex(const complex& other);

	complex operator+ (complex);
	complex operator- (complex);
	complex operator/ (complex);
	//complex operator=(const complex& c);
	
	bool operator> (complex);
	bool operator< (complex);
	
	friend complex pow(complex, double);



	friend ostream& operator<<(ostream&, complex);
	friend istream& operator>>(istream&, complex&);

};

