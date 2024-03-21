#include <SoftwareSerial.h>

SoftwareSerial lora_software_serial(12, 13);

int baud_transmission_rate = 9600;

float distance_between_sensor;
float duration_of_sensor;
int pin_echo = 13;
int pin_trigger = 10;

int in1 = 2; 
int in2 = 4; 
int enA = 3; 

int in3 = 5;
int in4 = 7;
int enB = 6;

int set_distance = 100;

void intitialize_lora_connection(String command_initialization){
  lora_software_serial.println(command_initialization);
  while(lora_software_serial.available()){
        Serial.write(lora_software_serial.read());
      }
  delay(1000);
}

void setup() {
  lora_software_serial.begin(baud_transmission_rate);
  Serial.begin(baud_transmission_rate);   

  pinMode(pin_echo, INPUT);
  pinMode(pin_trigger, OUTPUT);

  pinMode(enA, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  digitalWrite(in1, LOW); 
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  digitalWrite(enA, 100);
  digitalWrite(enB, 100);
 
  intitialize_lora_connection("AT+ADDRESS=9\r\n");
  intitialize_lora_connection("AT+NETWORKID=10\r\n");
  
}




void loop() {
  while (lora_software_serial.available()){
    if (lora_software_serial.available()){
      char message_from_transcieving_lora = char(lora_software_serial.read());

      if (message_from_transcieving_lora == 'm')
        {
            if (message_from_transcieving_lora == 'l') 
            {
                left();
            }
            else if (message_from_transcieving_lora == 'f') 
            {
                forward();
            }
            else if (message_from_transcieving_lora == 'r') 
            {
                right();
            }
            else if (message_from_transcieving_lora == 'b') 
            {
                backwards();
            }
        }

      else if (message_from_transcieving_lora == 'a')
        {
            digitalWrite(pin_trigger, LOW);
            delayMicroseconds(2);
            digitalWrite(pin_echo, HIGH);
            delayMicroseconds(10);
            digitalWrite(pin_trigger, LOW);
            distance_between_sensor = pulseIn(pin_echo, HIGH) * (0.034 / 2);

            if (distance_between_sensor > set_distance){
                forward();
            }

            else if (distance_between_sensor < set_distance){
                right();
            }

            else if (distance_between_sensor < set_distance){
                left();
            }

            else if (distance_between_sensor < set_distance){
                stopMoving();
            }
        }

    }
  }
}

void forward(){
  digitalWrite(in1, HIGH); 
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  digitalWrite(enA, 75);
  digitalWrite(enB, 75);
  delay(1000);
}

void backwards(){
  digitalWrite(in1, LOW); 
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  digitalWrite(enA, 75);
  digitalWrite(enB, 75);
  delay(1000);

}

void left(){
  digitalWrite(in1, HIGH); 
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  digitalWrite(enA, 50);
  digitalWrite(enB, 50);
  delay(250);

}

void right(){
  digitalWrite(in1, LOW); 
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  digitalWrite(enA, 50);
  digitalWrite(enB, 50);
  delay(250);

}

void stopMoving(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  digitalWrite(enA, 0);
  digitalWrite(enB, 0);
}
