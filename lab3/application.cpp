#include "application.h"
#include "polynom.h"
#include <iostream>
#include "array.h"
#include "number.h"
#include "complex.h"

using namespace std;

TApplication::TApplication()
{
    array = TArray();
}

int TApplication::exec()
{

    int ch;
    Polynom poly;
    while (true) {
        ch = menu();
        int degree;
        number a_n;
        number x;
        number newValue;
        number result;
        int newSize;
        switch (ch)
        {
        case 0:
            return 0;
        case 1:
            cout << "Введите степень полинома: ";
            cin >> degree;
            cout << "Введите старший коэффициент: ";
            cin >> a_n;

            poly = Polynom(degree, a_n); 
            break;
        case 2:
            cout << "Введите степень коэффициента для изменения: ";
            cin >> degree;
            cout << "Введите новое значение: ";
            cin >> newValue;
            poly.setCoefficient(degree, newValue);
            break;
        case 3:
            cout << "Введите значение x: ";
            cin >> x;
            result = poly.evaluate(x);
            cout << "Значение полинома в точке " << x << ": " << result << endl;
            break;
            
        case 4:
            cout << "Введите новую размерность массива корней: ";
            cin >> newSize;
            poly.resizeRoots(newSize);     
            break;

        case 5:
            poly.printRoots();
            break;

        default:
            cout << "Неверный выбор. Пожалуйста, попробуйте снова." << endl;
            break;

        }
    }

}

int TApplication::menu() {
    int ch;
    cout << "0-Выход" << endl;
    cout << "1-Инициализация полинома" << endl;
    cout << "2-Изменение старшего коэффициента или корня полинома" << endl;
    cout << "3-Вычисление значения полинома в заданной точке" << endl;
    cout << "4-Изменение размерности массива корней" << endl;
    cout << "5-Вывод текущего полинома в форме p(x) = an(x-rn)(x-rn-1) ... (x-r1)" << endl;
    cout << "Введите номер команды: "; 
    cin >> ch;
    return ch;
}


