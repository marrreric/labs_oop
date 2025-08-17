#ifndef TARRAY_H // Защита от многократного включения
#define TARRAY_H

#include <iostream>
#include <stdexcept>

template <class number>
class TArray {
private:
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


    template <class T>
    friend std::ostream& operator << (std::ostream&, const TArray<T>&);
    TArray& operator=(const TArray&);
};

template<class number>
TArray<number>::TArray() : elements(nullptr), size(0) {}

template<class number>
TArray<number>::TArray(const TArray& arr) : size(arr.size) {
    elements = new number[size];
    for (unsigned i = 0; i < size; i++) {
        elements[i] = arr.elements[i];
    }
}

template<class number>
TArray<number>::TArray(unsigned n) : size(n) {
    if (n == 0) {
        elements = nullptr;
    } else {
        elements = new number[size];
        for (unsigned i = 0; i < size; i++) {
            elements[i] = number(); // Инициализация значения по умолчанию
        }
    }
}

template<class number>
TArray<number>::~TArray() {
    delete[] elements; // Удаление массива
}

template<class number>
unsigned TArray<number>::getSize() const {
    return size;

}

template<class number>
void TArray<number>::resize(unsigned newSize) {
    if (newSize == size) {
        return;
    }

    number* temp = new number[newSize];
    for (unsigned i = 0; i < newSize; i++) {
        if (i < size) {
            temp[i] = elements[i];
        } else {
            temp[i] = number(); // Инициализация нового элемента по умолчанию
        }
    }

    delete[] elements;
    elements = temp;
    size = newSize;
}
template<class number>
number& TArray<number>::operator[](int index) {
    if (index < 0 || static_cast<unsigned>(index) >= size) {
        throw std::out_of_range("Index out of bounds");
    }
    return elements[index];
}

template<class number>
number& TArray<number>::operator[](unsigned index) const {
    if (index >= size) {
        throw std::out_of_range("Index out of bounds");
    }
    return elements[index];
}

template<class number>
void TArray<number>::setElement(unsigned index, number value) {
    if (index >= size)
        throw std::out_of_range("Index out of bounds");
    elements[index] = value;
}

template<class number>
number TArray<number>:: getElement(unsigned index) const {
    if (index >= size)
        throw std::out_of_range("Index out of bounds");
    return elements[index];
}

template<class number>
TArray<number>& TArray<number>:: operator=(const TArray<number>& rvalue) {
    if (this != &rvalue) {
        delete[] elements;

        size = rvalue.size;
        elements = new number[size];
        for (unsigned i = 0; i < size; i++) {
            elements[i] = rvalue.elements[i];
        }
    }
    return *this;
}

template<class number>
std::ostream& operator<<(std::ostream& out, const TArray<number>& arr) {
    for (unsigned i = 0; i < arr.size; i++) {
        out << arr.elements[i] << " ";
    }
    return out;
}

#endif // TARRAY_H

