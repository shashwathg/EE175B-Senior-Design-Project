// Robot-side receiver for the Unexploded Weapons Detecting Robot (EE 175A/B, UC Riverside)
//
// Receives single-letter commands over LoRa from the operator-side transceiver:
//   'm' = manual mode, 'a' = autonomous mode
//   'f' = forward, 'b' = backward, 'l' = left, 'r' = right (manual mode only)
//
// In manual mode, each direction command moves the robot for a short burst and then stops.
// In autonomous mode, the robot drives forward while the ultrasonic sensor sees more than
// set_distance cm of clear space, and turns right to avoid anything closer.

#include <SoftwareSerial.h>

// LoRa module on pins 12 (RX) and 13 (TX)
SoftwareSerial lora_software_serial(12, 13);
const long baud_transmission_rate = 9600;

// HC-SR04 ultrasonic sensor
// Echo moved from pin 13 to pin 8, because pin 13 is the LoRa serial TX pin
const int pin_trigger = 10;
const int pin_echo = 8;
const float set_distance = 100.0;            // cm
const unsigned long echo_timeout_us = 30000;  // about 5 m round trip; no echo means the path is clear

// L298N motor driver (enA and enB are PWM pins for speed control)
const int in1 = 2;
const int in2 = 4;
const int enA = 3;
const int in3 = 5;
const int in4 = 7;
const int enB = 6;

const int drive_speed = 75;   // PWM duty, 0 to 255
const int turn_speed = 50;
const int drive_time_ms = 1000;
const int turn_time_ms = 250;

enum Mode { MANUAL, AUTONOMOUS };
Mode current_mode = MANUAL;

void initialize_lora_connection(const String &command_initialization) {
  lora_software_serial.print(command_initialization);
  delay(1000);
  while (lora_software_serial.available()) {
    Serial.write(lora_software_serial.read());
  }
}

void setup() {
  lora_software_serial.begin(baud_transmission_rate);
  Serial.begin(baud_transmission_rate);

  pinMode(pin_trigger, OUTPUT);
  pinMode(pin_echo, INPUT);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  stopMoving();

  initialize_lora_connection("AT+ADDRESS=9\r\n");
  initialize_lora_connection("AT+NETWORKID=10\r\n");
}

void loop() {
  char command;
  if (readLoraCommand(command)) {
    handleCommand(command);
  }

  if (current_mode == AUTONOMOUS) {
    autonomousStep();
  }
}

// The LoRa module reports received data as: +RCV=<address>,<length>,<data>,<RSSI>,<SNR>
// This reads one full line and returns the first character of <data>.
bool readLoraCommand(char &command) {
  if (!lora_software_serial.available()) {
    return false;
  }

  String line = lora_software_serial.readStringUntil('\n');
  line.trim();
  if (!line.startsWith("+RCV=")) {
    return false;
  }

  int first_comma = line.indexOf(',');
  int second_comma = line.indexOf(',', first_comma + 1);
  if (first_comma < 0 || second_comma < 0 || second_comma + 1 >= (int)line.length()) {
    return false;
  }

  command = line.charAt(second_comma + 1);
  return true;
}

void handleCommand(char command) {
  switch (command) {
    case 'm':
      current_mode = MANUAL;
      stopMoving();
      break;
    case 'a':
      current_mode = AUTONOMOUS;
      break;
    case 'f':
      if (current_mode == MANUAL) { forward(); delay(drive_time_ms); stopMoving(); }
      break;
    case 'b':
      if (current_mode == MANUAL) { backwards(); delay(drive_time_ms); stopMoving(); }
      break;
    case 'l':
      if (current_mode == MANUAL) { left(); delay(turn_time_ms); stopMoving(); }
      break;
    case 'r':
      if (current_mode == MANUAL) { right(); delay(turn_time_ms); stopMoving(); }
      break;
    default:
      break;
  }
}

float readDistanceCm() {
  digitalWrite(pin_trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(pin_trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(pin_trigger, LOW);

  unsigned long duration_us = pulseIn(pin_echo, HIGH, echo_timeout_us);
  if (duration_us == 0) {
    return -1.0;  // no echo within range
  }
  return duration_us * 0.034 / 2.0;
}

void autonomousStep() {
  float distance_cm = readDistanceCm();

  if (distance_cm < 0 || distance_cm > set_distance) {
    forward();
  } else {
    right();
    delay(turn_time_ms);
  }
  delay(60);  // let the last ultrasonic echo die out before the next reading
}

void setMotors(int a1, int a2, int b1, int b2, int speed) {
  digitalWrite(in1, a1);
  digitalWrite(in2, a2);
  digitalWrite(in3, b1);
  digitalWrite(in4, b2);
  analogWrite(enA, speed);
  analogWrite(enB, speed);
}

void forward()    { setMotors(HIGH, LOW, HIGH, LOW, drive_speed); }
void backwards()  { setMotors(LOW, HIGH, LOW, HIGH, drive_speed); }
void left()       { setMotors(HIGH, LOW, LOW, HIGH, turn_speed); }
void right()      { setMotors(LOW, HIGH, HIGH, LOW, turn_speed); }
void stopMoving() { setMotors(LOW, LOW, LOW, LOW, 0); }
