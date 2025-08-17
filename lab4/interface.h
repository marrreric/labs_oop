#ifndef INTERFACE_H
#define INTERFACE_H
#include "polynom.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class interface;
}
QT_END_NAMESPACE

class interface : public QMainWindow
{
    Q_OBJECT

public:
    interface(QWidget *parent = nullptr);
    ~interface();

private slots:
    void on_radioButton_create_clicked();

    void on_radioButton_edit_k_clicked();

    void on_radioButton_eval_x_clicked();

    void on_radioButton_edit_s_clicked();

    void on_radioButton_output_clicked();

    void on_pushButton_clicked();

private:
    Ui::interface *ui;
    Polynom poly;
    unsigned ch;
};
#endif // INTERFACE_H
