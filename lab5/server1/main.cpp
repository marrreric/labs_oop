#include "applications.h"
#include <QHostAddress>

int main(int argc, char *argv[])
{
    CommParams pars = {QHostAddress::LocalHost, QHostAddress::LocalHost, 8080, 8081};
    Applications a(pars, argc, argv);
    return a.exec();
}
