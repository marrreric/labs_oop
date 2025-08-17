#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "si.h"
#include "sin.h"
#include "complex.h"
#include <QMessageBox>

#include "number.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
    , scene(new QGraphicsScene(this))

{
    ui->setupUi(this);
    ui->graphView->setScene(scene);
    ch = 0;
}

MainWindow::~MainWindow()
{
    delete ui;
    delete scene;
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


void MainWindow::on_plotButton_clicked()
{
    double minRange = ui->minEdit->text().toDouble();
    double maxRange = ui->maxEdit->text().toDouble();

    if (minRange >= maxRange) {
        QMessageBox::warning(this, "Ошибка", "Минимум должен быть меньше максимума");
        return;
    }


    unsigned int degree = ui->precisionSpinBox->value();

    scene->clear();

    QVector<QPointF> points;
    int width = ui->graphView->width();
    int height = ui->graphView->height();
    double step = (maxRange - minRange) / width;


    if (ui->sinRadio_2->isChecked()) {
        TFsin<double> sinFunction(degree);
        for (double x = minRange; x <= maxRange; x += step) {
            double y = sinFunction(x);
            points.append(QPointF(x, y));
        }
    } else if (ui->siRadio->isChecked()) {
       TFSi<double> siFunction(degree);
        for (double x = minRange; x <= maxRange; x += step) {
            double y = siFunction(x);
            points.append(QPointF(x, y));
        }
    }


    double xScale = width / (maxRange - minRange);
    double yScale = height / 2.0;

    QPen pen(Qt::blue);
    for (int i = 0; i < points.size() - 1; ++i) {
        QPointF p1 = points[i];
        QPointF p2 = points[i + 1];
        p1.setX((p1.x() - minRange) * xScale);
        p1.setY(-p1.y() * yScale + height / 2);
        p2.setX((p2.x() - minRange) * xScale);
        p2.setY(-p2.y() * yScale + height / 2);
        scene->addLine(QLineF(p1, p2), pen);
    }
}


void MainWindow::on_sinRadio_2_clicked()
{
    scene->clear();
    on_plotButton_clicked();
}


void MainWindow::on_siRadio_clicked()
{
    scene->clear();
    on_plotButton_clicked();
}

