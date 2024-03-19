#ifndef DIALOG_H
#define DIALOG_H

#include <QMessageBox>
#include <QDebug>
#include <QSerialPort>
#include <QDialog>
#include <QSerialPortInfo>

QT_BEGIN_NAMESPACE
namespace Ui {
class Dialog;
}
QT_END_NAMESPACE

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();


class Dialog : public QDialog
{
    Q_OBJECT

private:
    void send_message_to_transciever_arduino(const QByteArray &send_message_to_transciever_arduino);
    Ui::Dialog *ui;
    QString port_title_arduino;
    quint16 arduino_id= 9025;
    bool arduino_ready;
    quint16 arduino_product_id = 67;
    QSerialPort *arduino_uno_new;
    QString port_title_arduino;
    bool arduino_ready;

private slots:

    void on_right_button_pressed();

    void on_right_button_released();

    void on_autonamou_button_pressed();

    void on_autonamou_button_released();

    void on_manual_button_pressed();

    void on_manual_button_released();

    void on_backward_button_pressed();

    void on_backward_button_released();

    void on_left_button_pressed();

    void on_left_button_released();

    void on_forward_button_pressed();

    void on_forward_button_released();

    void on_right_button_pressed();

    void on_right_button_released();



};
#endif
