int sensorPin = A0; // select the input pin for the voltage measurement
float voltage = 0; // variable to store the voltage value

void setup() {
  Serial.begin(9600); // setup serial communication at 9600 baud
}

void loop() {
  int sensorValue = analogRead(sensorPin); // read the value from the sensor
  voltage = (sensorValue *5)/1024.0; // convert the value to voltage
  Serial.println(voltage); // send the voltage value to the serial monitor
  delay(100); // wait 100 milliseconds before reading the sensor again
}
