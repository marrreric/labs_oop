#ifndef ARRAY_H
#define ARRAY_H
#include "number.h"
#include "math.h"
#include "algorithm"
class TArray
{
    number* elements;
    unsigned size;

public:
    TArray();

    TArray(unsigned);
    ~TArray();
    TArray(const TArray&);

    unsigned getSize() const;

    void resize(unsigned);

    number& operator[](int);
    number& operator[](unsigned) const;
    void setElement(unsigned, number);
    number getElement(unsigned) const;

    TArray& operator=(const TArray&);
    friend std::ostream& operator << (std::ostream&, const TArray&);
};

#endif // ARRAY_H
