#include <SoftwareSerial.h>

SoftwareSerial lora_software_serial(6, 7);
int baud_transmission_rate = 9600;

void setup() {
  lora_software_serial.begin(baud_transmission_rate);
  Serial.begin(baud_transmission_rate);
  
  lora_software_serial.write("AT+ADDRESS=8\r\n");
  delay(1000);

  lora_software_serial.write("AT+BAND=915000000\r\n");
  delay(1000);

  lora_software_serial.write("AT+NETWORKID=10\r\n");
  delay(1000);
}


void loop() {  
  if (Serial.available()) {
    char motor_command_from_QT = Serial.read();

    if (motor_command_from_QT == 'm'){
        lora_software_serial.write("AT+SEND=7,1,m\r\n");
    }

    else if (motor_command_from_QT == 'a'){
        lora_software_serial.write("AT+SEND=7,1,a\r\n");
    }

    else if (motor_command_from_QT == 'b'){
        lora_software_serial.write("AT+SEND=7,1,b\r\n");
    }

    else if (motor_command_from_QT == 'l'){
        lora_software_serial.write("AT+SEND=7,1,l\r\n");
    }

    else if (motor_command_from_QT == 'r'){
        lora_software_serial.write("AT+SEND=7,1,r\r\n");
    }

    else if (motor_command_from_QT == 'f') {
        lora_software_serial.write("AT+SEND=7,1,f\r\n");
    } 

    else if (motor_command_from_QT == 'b'){
        lora_software_serial.write("AT+SEND=7,1,b\r\n");
    }

  }

}





