int metal_detector_voltage_readings = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  metal_detector_voltage_readings = analogRead(A0);

  if (metal_detector_voltage_readings < 250){
    Serial.println(metal_detector_voltage_readings);
  }

  else if (metal_detector_voltage_readings > 250)
  {
    Serial.println(metal_detector_voltage_readings);
  }
  delay(1000);
}
