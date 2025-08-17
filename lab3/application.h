#pragma once
#include "array.h"
class TApplication
{
public:
    TApplication();
    int exec();
    
private:
    int menu();
    TArray array;

};
