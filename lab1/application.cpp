#include "application.h"
#include <iostream>
#include "array.h"
#include "number.h"

using namespace std;

TApplication::TApplication()
{
    // Создание массива по умолчанию
    array = TArray(5, 0);
}

int TApplication::exec()
{

    int ch;
    number a=1;
    int b = 0;
    while (true){
        ch = menu();
        switch(ch)
        {
        case 0:
            return 0;
        case 1:

            array.input();

            break;
        case 2:
            return 0;
        case 3:
            return 0;
        case 4:
            return 0;
        case 5:
            return 0;
        case 6:
            return 0;
        case 7:
            return 0;
        default:
            break;

        }
    }


}

int TApplication::menu()
{
    int ch;
    cout<<"0-exit"<<endl<<">";
    cout<<"1-Vvod"<<endl<<">";
    cout<<"2-Cko"<<endl<<">";
    cout<<"3-SortUp"<<endl<<">";
    cout<<"4-SortDown"<<endl<<">";
    cout<<"5-Change rasmer"<<endl<<">";
    cout<<"6-Ismenenie znachenia elementa"<<endl<<">";
    cout<<"7-Vvivod"<<endl<<">";

    cin>>ch;
    return ch;
}
