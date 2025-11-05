/*Example sketch to control a stepper motor with A4988/DRV8825 stepper motor driver and Arduino without a library. More info: https://www.makerguides.com */

// Define the stepper motors and the pins the will use
//AccelStepper LeftBackWheel(1, 42, 43);   // (Type:driver, STEP, DIR) - Stepper1
//AccelStepper LeftFrontWheel(1, 40, 41);  // Stepper2
//AccelStepper RightBackWheel(1, 44, 45);  // Stepper3
//AccelStepper RightFrontWheel(1, 46, 47); // Stepper4
// Define stepper motor connections and steps per revolution:
#define dirPin_FR 47
#define stepPin_FR 46

#define dirPin_FL 41
#define stepPin_FL 40

#define dirPin_RR 45
#define stepPin_RR 44

#define dirPin_RL 43
#define stepPin_RL 42

#define stepsPerRevolution 500

void setup() {
  // Declare pins as output:
  pinMode(stepPin_FR, OUTPUT);
  pinMode(stepPin_FL, OUTPUT);
  pinMode(stepPin_RR, OUTPUT);
  pinMode(stepPin_RL, OUTPUT);
  pinMode(dirPin_FR, OUTPUT);
  pinMode(dirPin_FL, OUTPUT);
  pinMode(dirPin_RR, OUTPUT);
  pinMode(dirPin_RL, OUTPUT);
}

void loop() {
   // Set the spinning direction clockwise:
  digitalWrite(dirPin_FR, HIGH);
  digitalWrite(dirPin_FL, HIGH);
  digitalWrite(dirPin_RR, HIGH);
  digitalWrite(dirPin_RL, HIGH);

  // Spin the stepper motor 5 revolutions fast:
  for (int i = 0; i < 5 * stepsPerRevolution; i++) {
    // These four lines result in 1 step:
    digitalWrite(stepPin_FR, HIGH);
    digitalWrite(stepPin_FL, HIGH);
    digitalWrite(stepPin_RR, HIGH);
    digitalWrite(stepPin_RL, HIGH);
    delayMicroseconds(1000);
    digitalWrite(stepPin_FR, LOW);
    digitalWrite(stepPin_FL, LOW);
    digitalWrite(stepPin_RR, LOW);
    digitalWrite(stepPin_RL, LOW);
    delayMicroseconds(1000);
  }

  delay(2000);

  // Set the spinning direction counterclockwise:
  digitalWrite(dirPin_FR, LOW);
  digitalWrite(dirPin_FL, LOW);
  digitalWrite(dirPin_RR, LOW);
  digitalWrite(dirPin_RL, LOW);

    // Spin the stepper motor 5 revolutions fast:
  for (int i = 0; i < 5 * stepsPerRevolution; i++) {
    // These four lines result in 1 step:
    digitalWrite(stepPin_FR, HIGH);
    digitalWrite(stepPin_FL, HIGH);
    digitalWrite(stepPin_RR, HIGH);
    digitalWrite(stepPin_RL, HIGH);
    delayMicroseconds(1000);
    digitalWrite(stepPin_FR, LOW);
    digitalWrite(stepPin_FL, LOW);
    digitalWrite(stepPin_RR, LOW);
        delayMicroseconds(1000);
  }

  delay(2000);
}