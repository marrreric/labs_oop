#include "application.h"

#include <iostream>
#include "array.h"
#include "number.h"
#include "complex.h"

using namespace std;

TApplication::TApplication()
{
    // Создание массива по умолчанию
    array = TArray();
}

int TApplication::exec()
{

    int ch;
    
    while (true) {
        ch = menu();
        complex newValue;
        switch (ch)
        {
        case 0:
            return 0;
        case 1:
            cout << "Введите элементы массива:\n";
            if (array.getSize() == 0) {
                cout << "Массив нулевой. Измените размерность массива\n";
            }
            else {
                array.input();
                cout << "Значения массива были введены.\n";
            }
            break;
        case 2:
            // Расчет среднего и СКО
            cout << "Среднее: " << array.average() << "\n";
            cout << "Среднеквадратичное отклонение: " << array.standardDeviation() << "\n";
            break;
        case 3:
            array.sortAscending();
            cout << "Сортировка выполнена\n";
            break;
        case 4:
            array.sortDescending();
            cout << "Сортировка выполнена\n";
            break;
        case 5:
            // Изменение размерности массива
            int newSize;
            cout << "Введите новый размер массива: ";
            cin >> newSize;
            array.resize(newSize);
            cout << "Размер массива был изменен.\n";
            break;
        case 6:
            // Изменение значения выбранного элемента массива
            int index;
            //complex newValue;//popaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa
            cout << "Введите индекс элемента массива: ";
            cin >> index;
            cout << "Введите новое значение: ";
            cin >> newValue;
            if (index >= 0 && index < array.getSize()) {
                array.setElement(index, newValue);
                cout << "Значение элемента было изменено.\n";
            }
            else {
                cout << "Недопустимый индекс элемента.\n";
            }
            break;
        case 7:
            // Вывод элементов массива
            cout << "Элементы массива: ";
            array.output();
            break;
        default:
            break;

        }
    }


}

int TApplication::menu()
{
    int ch;
    cout << "0-Выход" << endl << ">";
    cout << "1-Ввод значений массива" << endl << ">";
    cout << "2-Расчет среднего и СКО элементов массива" << endl << ">";
    cout << "3-Сортировка по возрастанию" << endl << ">";
    cout << "4-Сортировка по убыванию" << endl << ">";
    cout << "5-Изменение размерности массива" << endl << ">";
    cout << "6-Изменение значения выбранного элемента массива" << endl << ">";
    cout << "7-Вывод элементов массива" << endl << ">";

    cin >> ch;
    return ch;
}
