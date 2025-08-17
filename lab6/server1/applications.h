#ifndef APPLICATIONS_H
#define APPLICATIONS_H
#include "polynom.h"
#include "number.h"
#include "array.h"
#include "communicator.h"

#include <string>
#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
enum Mode {
    COMPLEX,
    DOUBLE
};

class Applications: public QCoreApplication
{
    Q_OBJECT
    Communicator* com;
    Polynom<complex> Cpoly;
    Polynom<double> Dpoly;
    Mode m;


public:
    Applications(CommParams& pars, int argc, char *argv[]);
    ~Applications();


signals:
    void send(QByteArray);
private slots:
    void Message(QByteArray);
};

#endif // APPLICATIONS_H
