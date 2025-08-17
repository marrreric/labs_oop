#include <iostream>
#include <locale.h>
#include "application.h"

int main()
{
    setlocale(LC_ALL, "Russian");
    TApplication array;

    return array.exec();
}