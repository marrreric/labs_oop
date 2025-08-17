#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include"function.h"
#include"polynom.h"
#include "number.h"

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:


    void on_radioSin_clicked();

    void on_radioSi_clicked();

    void on_pushButton_clicked();

    void on_plotButton_clicked();

    void on_sinRadio_2_clicked();

    void on_siRadio_clicked();

private:
    Ui::MainWindow *ui;
    unsigned ch;
    Polynom<complex> poly;
    QGraphicsScene *scene;
};
#endif // MAINWINDOW_H
