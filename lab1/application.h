#ifndef TAPPLICATION_H
#define TAPPLICATION_H
#include "array.h"

class TApplication
{
public:
    TApplication();


    int exec();
    //int menu();
private:
    int menu();
    TArray array;



};

#endif // TAPPLICATION_H


