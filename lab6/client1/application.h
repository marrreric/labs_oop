#ifndef APPLICATION_H
#define APPLICATION_H
#include <QApplication>
#include <QByteArray>
#include <QObject>
#include "communicator.h"
#include "interface.h"



class Application : public QApplication
{
    Q_OBJECT
public:
    Application(CommParams& pars, int argc, char *argv[], QWidget* parent = nullptr);
    ~Application();
private:
    MainWindow* interface;
    Communicator* com;

public slots:
    void toCom(QByteArray);
    void fromCom(QByteArray);
signals:
    void displayAnswer(QString);
};

#endif // APPLICATION_H
