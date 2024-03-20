int in1 = 7;
int in2 = 8;
int enA = 9; //PWM
int in3 = 10;
int in4 = 12;
int enB = 11; //PWM

const byte encoder1pinA = 2;
const byte encoder1pinB = 4; 
const byte encoder2pinA = 3; 
const byte encoder2pinB = 5; 

byte encoder1PinALast;
byte encoder2PinALast;
int duration1 = 0; // Encoder 1 pulse count
int duration2 = 0; // Encoder 2 pulse count
boolean Direction1 = true; // Encoder 1 rotation direction
boolean Direction2 = true; // Encoder 2 rotation direction

const float C = 60.4; // circumference of the track in cm
float distance = 0; 
float distance_feet = 0; 

float distance1 = 0; 
float distance2 = 0;
float current_distance = 0;
int signal = 0; 

void setup() {
  Serial.begin(57600);
  EncoderInit();
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  digitalWrite(in1, LOW); 
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  analogWrite(enA, 0); 
  analogWrite(enB, 0);
}

void loop() {
  //Serial.print("Run");
  delay(250);
  duration1 = 0; 
  duration2 = 0; 

  if ((distance_feet < 5) && (signal == 0)){
    Serial.print("Distance in Feet: ");
    Serial.println(distance_feet);
    distance1 = (duration1 / 16.0) * C;
    distance2 = (-duration2 / 16.0) * C;
    current_distance = abs((distance1 + distance2/2.0));
    distance += current_distance;
    distance_feet = distance/30.48;
    Forward();
  }

  else{

  StopMotors();
  signal = 1; 
  
  }
}

void EncoderInit(){
  pinMode(encoder1pinB, INPUT);
  pinMode(encoder2pinB, INPUT);
  attachInterrupt(digitalPinToInterrupt(encoder1pinA), EncoderInterrupt1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encoder2pinA), EncoderInterrupt2, CHANGE);
}

void EncoderInterrupt1(){
  byte Lstate = digitalRead(encoder1pinA);
  if ((encoder1PinALast == LOW) && (Lstate == HIGH)){
    byte val = digitalRead(encoder1pinB);
    if((val == LOW) && Direction1){
      Direction1 = false;
    }
    else if ((val == HIGH) && !Direction1){
      Direction1 = true;
    }
  }
  encoder1PinALast = Lstate; 

  if(!Direction1)
    duration1++;
  else
    duration1--;
}

void EncoderInterrupt2(){
  byte Lstate = digitalRead(encoder2pinA);
  if ((encoder2PinALast == LOW) && (Lstate == HIGH)){
    byte val = digitalRead(encoder2pinB);
    if((val == LOW) && Direction2){
      Direction2 = false;
    }
    else if ((val == HIGH) && !Direction2){
      Direction2 = true;
    }
  }
  encoder2PinALast = Lstate; 

  if(!Direction2)
    duration2++;
  else
    duration2--;
}

void Forward() {
  digitalWrite(in1, HIGH); 
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, 64); 
  analogWrite(enB, 64);
}

void StopMotors(){
  digitalWrite(in1, HIGH); 
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, 0); 
  analogWrite(enB, 0);
  duration1 = 0; 
  duration2 = 0; 
  delay(100);
}