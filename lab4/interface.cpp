#include "interface.h"
#include "ui_mainwindow.h"


interface::interface(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::interface)
{
    ui->setupUi(this);
    ch = 0;
}

interface::~interface()
{
    delete ui;
}

void interface::on_radioButton_create_clicked()
{
    this->ch = 1;
}


void interface::on_radioButton_edit_k_clicked()
{

    this->ch = 2;
}

void interface::on_radioButton_eval_x_clicked()
{
    this->ch = 3;
}


void interface::on_radioButton_edit_s_clicked()
{
    this->ch = 4;
}


void interface::on_radioButton_output_clicked()
{
    this->ch = 5;
    ui->textBrowser_output->setText(QString::fromStdString(this->poly.StrC()) + "\n" +
                               QString::fromStdString(this->poly.StrR()));

}


void interface::on_pushButton_clicked()
{
    switch (ch) {
    case 1:
    {
        QString input = ui->textEdit_create->toPlainText();
        QStringList vvod = input.split("\n");
        number c(vvod[0].toStdString());
        TArray r(vvod.size() - 1);
        for (unsigned i = 1; i < vvod.size(); i++) {
            r.setElement(i - 1, number(vvod[i].toStdString()));
        }
        this->poly = Polynom(c, r);
        break;
    }
    case 2:
    {
        QString id = ui->LineEdit_ind->text(), val = ui->LineEdit_val->text();
        if (id.toInt() == -1) {
            poly.setCoefficient(number(val.toStdString()));
        } else {
            poly.setRoot(id.toUInt(), number(val.toStdString()));
        }
        break;
    }
    case 3:
    {
        QString x = ui->LineEdit_x->text();
        number result = poly.evaluate(number(x.toStdString()));
        ui->textBrowser_output->setText(QString::fromStdString(result.string()));
        break;
    }
    case 4:
    {
        QString s = ui->LineEdit_s->text();
        poly.resizeRoots(s.toUInt());
        break;
    }
    default:
        return;
    }

}


