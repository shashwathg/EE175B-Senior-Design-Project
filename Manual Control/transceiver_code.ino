#include <SoftwareSerial.h>

SoftwareSerial lora_software_serial(6, 7);
int baud_transmission_rate = 9600;

void send_initialization_command_to_lora(String initialization_command){
  lora_software_serial.println(initialization_command);
    while(lora_software_serial.available())
    {
      Serial.write(lora_software_serial.read());
    }
    delay(1000);

}

void send_to_reciever_lora(String motor_command){
    lora_software_serial.println(motor_command);
    while(lora_software_serial.available())
    {
      Serial.write(lora_software_serial.read());
    }
    delay(250);
}


void setup() {
  lora_software_serial.begin(baud_transmission_rate);
  Serial.begin(baud_transmission_rate);

  send_initialization_command_to_lora("AT+ADDRESS=8\r\n");
  send_initialization_command_to_lora("AT+NETWORKID=10\r\n");

}


void loop() {  
  if (Serial.available()) {
    char motor_command_from_QT = Serial.read();

    if (motor_command_from_QT == 'm'){
        send_to_reciever_lora("AT+SEND=9,1,m\r\n");
    }

    else if (motor_command_from_QT == 'a'){
        send_to_reciever_lora("AT+SEND=9,1,a\r\n");
    }

    else if (motor_command_from_QT == 'b'){
        send_to_reciever_lora("AT+SEND=9,1,b\r\n");
    }

    else if (motor_command_from_QT == 'l'){
        send_to_reciever_lora("AT+SEND=9,1,l\r\n");
    }

    else if (motor_command_from_QT == 'r'){
        send_to_reciever_lora("AT+SEND=9,1,r\r\n");
    }

    else if (motor_command_from_QT == 'f') {
        send_to_reciever_lora("AT+SEND=9,1,f\r\n");
    } 

  }
}
