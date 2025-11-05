#include <SoftwareSerial.h>

SoftwareSerial mySerial(10, 11); // RX, TX

int const UP_BTN = 2;
int const DOWN_BTN = 4;
int const LEFT_BTN = 5;
int const RIGHT_BTN = 3;
int const E_BTN = 6;
int const F_BTN = 7;
int const JOYSTICK_BTN = 8;
int const JOYSTICK_AXIS_X = A0;
int const JOYSTICK_AXIS_Y = A1;
int buttons[] = {UP_BTN, DOWN_BTN, LEFT_BTN, RIGHT_BTN, E_BTN, F_BTN, JOYSTICK_BTN};
// int outputValue = 0;        // value output to the PWM (analog out)
//===============================================================================
//  Initialization
//===============================================================================



void setup() {

  //Set all button pins as inputs with internal pullup resistors enabled.
  for (int i; i < 7; i++)  pinMode(buttons[i], INPUT_PULLUP);
  // Open serial communications and wait for port to open:
  Serial.begin(19200);

  // set the data rate for the SoftwareSerial port
  mySerial.begin(9600);

}

void loop() { // run over and over
  if (mySerial.available() > 0) {
    String data = mySerial.readStringUntil('\n');
    Serial.println(data);

  }

  int X_val = analogRead(A0);
  X_val = map(X_val, 0, 1023, 0, 255);

  mySerial.println(X_val);
  mySerial.write(X_val);
  
  delay(10);
}
