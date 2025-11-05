// Wheel length : 320mm
// 1meter per sec = 3.106 round per sec
// x meter /sec = 3.106 X x rev /sec
// when period = 1000, speed = 0.320m/3.2 sec = 0.1m/sec
// when period = 100, speed = 1m/sec
// x meter/sec = 100/x


unsigned long previousTime_L = 0;
unsigned long previousTime_R = 0;
//const unsigned long eventInterval = 1000;
long eventInterval_L = 10;
long eventInterval_R = 1;

bool stepperState_L = true ;
bool stepperState_R = true ;

const int enPin=8;
const int stepPin_L = 2; //X.STEP
const int dirPin_L = 5; // X.DIR
const int stepPin_R = 3; //Y.STEP
const int dirPin_R = 6; // Y.DIR


const int stepsPerRev=32000;
float speed_L = 0.2; //meter/sec
int period_L = int(100/speed_L);  // 1 pulse cycle time. 1 round requires 3200 pulse (3.2sec) with 1/32 setting. 
int half_cycle_duration_L = period_L/2; 	// microseconds


float speed_R = 0.2; //meter/sec
int period_R = int(100/speed_R);  // 1 pulse cycle time. 1 round requires 3200 pulse (3.2sec) with 1/32 setting. 
int half_cycle_duration_R = period_R/2; 	// microseconds

void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200);
  pinMode(enPin, OUTPUT);
 	digitalWrite(enPin, LOW);
 	pinMode(stepPin_L, OUTPUT);
 	pinMode(dirPin_L, OUTPUT);
 	pinMode(stepPin_R, OUTPUT);
 	pinMode(dirPin_R, OUTPUT);
 
 	Serial.println(F("CNC Shield Initialized"));
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currentTime_L = millis();
  unsigned long currentTime_R = millis();

  if (currentTime_L - previousTime_L >= eventInterval_L) {
    if (stepperState_L == true) {
      digitalWrite(stepPin_L, HIGH);
      stepperState_L = !stepperState_L;
    }
    else if (stepperState_L == false) {
      digitalWrite(stepPin_L, LOW);
      stepperState_L = !stepperState_L;
    }
    previousTime_L = currentTime_L; 
  }
  if (currentTime_R - previousTime_R >= eventInterval_R) {
    if (stepperState_R == true) {
      digitalWrite(stepPin_R, HIGH);
      stepperState_R = !stepperState_R;
    }
    else if (stepperState_L == false) {
      digitalWrite(stepPin_R, LOW);
      stepperState_R = !stepperState_R;
    }
    previousTime_R = currentTime_R; 
  }
}

