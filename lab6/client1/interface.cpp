#include "interface.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ch = 0;
    d = 1;
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::on_c_radioButton_clicked()
{
    this->d = 0;
}


void MainWindow::on_i_radioButton_clicked()
{
    this->d = 1;
}

void MainWindow::on_radioButton_create_clicked()
{
    this->ch = 1;

}


void MainWindow::on_radioButton_edit_k_clicked()
{
    this->ch = 2;

}


void MainWindow::on_radioButton_edit_x_clicked()
{
    this->ch = 3;

}


void MainWindow::on_radioButton_edit_s_clicked()
{
    this->ch = 4;

}


void MainWindow::on_radioButton_output_clicked()
{
    this->ch = 5;

}


void MainWindow::on_pushButton_clicked()
{
    QJsonDocument msg;
    QJsonObject request;
    request["type"] = QJsonValue(int(d));
    request["option"] = QJsonValue(int(ch));
    switch (ch) {
    case 1:
    {
        request["values"] = QJsonArray::fromStringList(ui->textEdit->toPlainText().split("\n"));
        msg.setObject(request);
        emit question(msg.toJson());
        break;
    }
    case 2:
    {
        QJsonArray vals = {ui->idxEdit->text().toInt(), ui->valEdit->text()};
        request["values"] = vals;
        msg.setObject(request);
        emit question(msg.toJson());
        break;
    }
    case 3:
    {
        request["x"] = QJsonValue(ui->xEdit->text());
        msg.setObject(request);
        emit question(msg.toJson());
        break;
    }
    case 4:
    {
        request["size"] = QJsonValue(ui->sizeEdit->text().toInt());
        msg.setObject(request);
        emit question(msg.toJson());
        break;
    }
    case 5:
    {
        msg.setObject(request);
        emit question(msg.toJson());
        break;
    }

    }
}

void MainWindow::answer(QString recieved) {
    QStringList data = {recieved.mid(0, recieved.indexOf(" ")), recieved.mid(recieved.indexOf(" ") + 1)};
    switch (data[0].toInt()) {
    case 3:
    case 5:
        ui->outbutBrowser->setText(data[1]);
        break;
    }
}




