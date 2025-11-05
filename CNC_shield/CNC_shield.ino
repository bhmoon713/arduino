// Wheel length : 320mm
// 1meter per sec = 3.106 round per sec
// x meter /sec = 3.106 X x rev /sec
// when period = 1000, speed = 0.320m/3.2 sec = 0.1m/sec
// when period = 100, speed = 1m/sec
// x meter/sec = 100/x
unsigned long previousTime_L = 0;
unsigned long previousTime_R = 0;

const int enPin=8;
const int stepPin_L = 2; //Left Motor.STEP
const int stepPin_R = 3; //Right Motor.STEP
const int dirPin_L = 5;  //Left Motor.DIR
const int dirPin_R = 6;  //Right Motor.DIR


const int stepsPerRev=32000;
float speed_L = 0.2; //meter/sec
int period_L = int(100/speed_L);  // 1 pulse cycle time. 1 round requires 3200 pulse (3.2sec) with 1/32 setting. 
int half_cycle_duration_L = period_L/2; 	// microseconds


float speed_R = 0.2; //meter/sec
int period_R = int(100/speed_R);  // 1 pulse cycle time. 1 round requires 3200 pulse (3.2sec) with 1/32 setting. 
int half_cycle_duration_R = period_R/2; 	// microseconds

// 
void setup() {
 	Serial.begin(9600);
 	pinMode(enPin, OUTPUT);
 	digitalWrite(enPin, LOW);
 	pinMode(stepPin_L, OUTPUT);
 	pinMode(dirPin_R, OUTPUT);
 	pinMode(stepPin_L, OUTPUT);
 	pinMode(dirPin_R, OUTPUT);
 
 	Serial.println(F("CNC Shield Initialized"));
}

void loop() {
 	Serial.println(F("Running clockwise"));
  control_left(speed_L)
  control_right(speed_R)
}

void control_left(speed_L,half_cycle_duration_L) {
 	if (speed_L > 0){
    digitalWrite(dirPin_L, HIGH); // Enables the motor to move in a particular direction
  }
  else
    digitalWrite(dirPin_L, LOW); // Enables the motor to move in a particular direction

  unsigned long currentTime_L = millis()
  if (currentTime_L - previousTime_L > = half_cycle_duration_R )
  digitalWrite(stepPin_L, HIGH);

  digitalWrite(stepPin_L, LOW);
  digitalWrite(stepPin_R, LOW);
  delayMicroseconds(half_cycle_duration_L);
}

void control_right(speed_L,half_cycle_duration_L ) {
 	if (speed_L > 0){
    digitalWrite(dirPin_L, HIGH); // Enables the motor to move in a particular direction
  }  
  else
    digitalWrite(dirPin_R, LOW); // Enables the motor to move in a particular direction
 	// Makes 200 pulses for making one full cycle rotation
  digitalWrite(stepPin_L, HIGH);
  digitalWrite(stepPin_R, HIGH);
  delayMicroseconds(half_cycle_duration_R);
  digitalWrite(stepPin_L, LOW);
  digitalWrite(stepPin_R, LOW);
  delayMicroseconds(half_cycle_duration_L);
}
