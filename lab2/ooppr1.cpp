// ooppr1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <locale.h>
#include "application.h"

int main()
{
    setlocale(LC_ALL, "Russian");
    TApplication array;

    return array.exec();
}