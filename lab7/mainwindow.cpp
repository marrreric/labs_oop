#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "si.h"
#include "sin.h"
#include "complex.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ch = 0;
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_radioSin_clicked()
{
    this->ch = 1; // Синус выбран
}

void MainWindow::on_radioSi_clicked()
{
    this->ch = 2; // Интегральный синус выбран
}

void MainWindow::on_pushButton_clicked()
{
    QString complexInput = ui->lineEdit_x->text();
    QString degreeInput = ui->lineEdit_degree->text();

    bool okDegree;
    int degree = degreeInput.toInt(&okDegree);
    if (complexInput.isEmpty() || !okDegree || degree < 0) {
        QMessageBox::warning(this, "Ошибка ввода", "Пожалуйста, введите корректное комплексное число и степень.");
        return;
    }

    complex z(complexInput.toStdString());


    if (ch == 1) {
        TFsin<complex> sinFunction(degree);
        complex result = sinFunction.evaluate(z);
        ui->lineEdit_output->setText(QString::fromStdString(result.string()));
    }
    else if (ch == 2) {
        TFSi<complex> siFunction(degree);
        complex result = siFunction.evaluate(z);
        ui->lineEdit_output->setText(QString::fromStdString(result.string()));
    }
    else {
        QMessageBox::warning(this, "Ошибка выбора", "Выберите функцию (синус или интегральный синус).");
    }
}

