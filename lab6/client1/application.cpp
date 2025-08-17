#include "application.h"

Application::Application(CommParams& pars, int argc, char *argv[],  QWidget* parent) : QApplication(argc, argv){
    com = new Communicator(pars);
    interface = new MainWindow;
    interface->show();
    connect(interface, &MainWindow::question, this, &Application::toCom);
    connect(com, &Communicator::recieved, this, &Application::fromCom);
    connect(this, &Application::displayAnswer, interface, &MainWindow::answer);
}

Application::~Application() {
    if (com != nullptr) delete com;
    if (interface != nullptr) delete interface;
}

void Application::fromCom(QByteArray msg) {
    QString ans;
    QJsonDocument rcvd = QJsonDocument::fromJson(msg);
    int option = rcvd["option"].toInt();
    int type = rcvd["type"].toInt();
    QString message = rcvd["message"].toString();

    ans = QString::number(option) + " " + message;
    emit displayAnswer(ans);
}

void Application::toCom(QByteArray msg) {
    com->send(msg);
}
