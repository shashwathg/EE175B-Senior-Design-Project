#include <QDebug>
#include "dialog.h"
#include <QtWidgets>
#include "ui_dialog.h"
#include <QSerialPortInfo>
#include <QSerialPort>
\


Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);

    port_title_arduino = "";
    arduino_ready = true;
    arduino_uno_new = new QSerialPort;



    foreach(const QSerialPortInfo &serialPortInfo, QSerialPortInfo::availablePorts()){
        if(serialPortInfo.hasVendorIdentifier() && serialPortInfo.hasProductIdentifier()){
            if(serialPortInfo.vendorIdentifier() == arduino_id){
                if(serialPortInfo.productIdentifier() == arduino_product_id){
                    port_title_arduino = serialPortInfo.portName();
                    arduino_ready = true;
                }
            }
        }
    }


    if(arduino_ready){
        arduino_uno_new->setPortName(port_title_arduino);
        arduino_uno_new->setParity(QSerialPort::NoParity);
        arduino_uno_new->setBaudRate(QSerialPort::Baud9600);
        arduino_uno_new->setStopBits(QSerialPort::OneStop);
        arduino_uno_new->setFlowControl(QSerialPort::NoFlowControl);
        arduino_uno_new->setDataBits(QSerialPort::Data8);
        arduino_uno_new->open(QSerialPort::WriteOnly);
    }
}

Dialog::~Dialog()
{
    if(arduino_uno_new->isOpen()){
        arduino_uno_new->close();
    }
    delete ui;
}

void Dialog::send_message_to_transciever_arduino(const QByteArray &message_lora) {
    if (arduino_uno_new->isOpen()) {
        arduino_uno_new->write(message_lora);
    }
}

void Dialog::on_left_button_pressed()
{
    send_message_to_transciever_arduino("l");
}

void Dialog::on_left_button_released()
{
    send_message_to_transciever_arduino("l");
}

void Dialog::on_manual_button_pressed()
{
    send_message_to_transciever_arduino("m");
}


void Dialog::on_manual_button_released()
{
    send_message_to_transciever_arduino("m");
}


void Dialog::on_right_button_pressed()
{
    send_message_to_transciever_arduino("r");
}

void Dialog::on_autonamou_button_pressed()
{
    send_message_to_transciever_arduino("a");
}


void Dialog::on_autonamou_button_released()
{
    send_message_to_transciever_arduino("a");
}


void Dialog::on_right_button_released()
{
    send_message_to_transciever_arduino("r");
}

void Dialog::on_backward_button_pressed()
{
    send_message_to_transciever_arduino("b");
}


void Dialog::on_backward_button_released()
{
    send_message_to_transciever_arduino("b");
}

void Dialog::on_forward_button_pressed()
{
    send_message_to_transciever_arduino("f");
}

void Dialog::on_forward_button_released()
{
    send_message_to_transciever_arduino("f");
}
