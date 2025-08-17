#ifndef INTERFACE_H
#define INTERFACE_H
#include <QMainWindow>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonValue>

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
    void on_radioButton_create_clicked();
    void on_radioButton_edit_k_clicked();
    void on_radioButton_edit_x_clicked();
    void on_radioButton_edit_s_clicked();
    void on_radioButton_output_clicked();
    void on_pushButton_clicked();

    void on_c_radioButton_clicked();

    void on_i_radioButton_clicked();

private:
    unsigned d;

    Ui::MainWindow *ui;
    unsigned ch;

signals:
    void question(QByteArray);

public slots:
    void answer(QString);

};
#endif // INTERFACE_H
