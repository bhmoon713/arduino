// Wheel length : 320mm
// 1meter per sec = 3.106 round per sec
// x meter /sec = 3.106 X x rev /sec
// when period = 1000, speed = 0.320m/3.2 sec = 0.1m/sec
// when period = 100, speed = 1m/sec
// 150 RPM = 150Rev/60sec= 2.5Rev/sec , 0.32* 2.5/sec = 0.8 meter /sec
// 60 RPM = 60Rev/60sec= 1Rev/sec , 0.32 meter/sec = 0.32 meter /sec
// 60 RMP = 0.32m/sec
// 255 pwm = 0.32m/sec
// x pwm = x/255*0.32m/sec, : 100 pwm= 0.125 m/s
// x m/s = x * 255/0.32 pwm, : 0.2 m/s = 160 pwm
// linear.x = x * 796.875 pwm  and max x = 0.32 m/sec


// x meter/sec = 100/x
int toff_Time = 0;

// Motor A connections
int enA = 9;
int in1 = 8;
int in2 = 7;
// Motor B connections
int enB = 3;
int in3 = 5;
int in4 = 4;

void setup() {
	// Set all the motor control pins to outputs
	pinMode(enA, OUTPUT);
	pinMode(enB, OUTPUT);
	pinMode(in1, OUTPUT);
	pinMode(in2, OUTPUT);
	pinMode(in3, OUTPUT);
	pinMode(in4, OUTPUT);
	
	// Turn off motors - Initial state
	digitalWrite(in1, LOW);
	digitalWrite(in2, LOW);
	digitalWrite(in3, LOW);
	digitalWrite(in4, LOW);
}

void loop() {
  //directionControl();
	//turn_off_motors(2);
	//speedControl();
  go_front(3000,255);
	stop(2000,0);
  go_back(3000,255);
  stop(2000,0);
  turn_clockwise(3000,255);
  stop(2000,0);  
  turn_counterclockwise(3000,255);
  stop(2000,0); 
  
  //analogWrite(enA, 255);  //77.90 sec                         : 
	//analogWrite(enB, 255);  //39 sec for 100 rev 38.53, 40.81  ; 1 sec = 2.5 rev  , 0.8m/sec 
}

// This function lets you control spinning direction of motors
void directionControl() {
	// Set motors to maximum speed
	// For PWM maximum possible values are 0 to 255
	analogWrite(enA, 255);
	analogWrite(enB, 255);

	// Turn on motor A & B
	digitalWrite(in1, HIGH);
	digitalWrite(in2, LOW);
	digitalWrite(in3, HIGH);
	digitalWrite(in4, LOW);
	delay(2000);
	
  // Turn off motors
	digitalWrite(in1, LOW);
	digitalWrite(in2, LOW);
	digitalWrite(in3, LOW);
	digitalWrite(in4, LOW);
  delay(1000);

	// Now change motor directions
	digitalWrite(in1, LOW);
	digitalWrite(in2, HIGH);
	digitalWrite(in3, LOW);
	digitalWrite(in4, HIGH);
	delay(2000);
	
	// Turn off motors
	digitalWrite(in1, LOW);
	digitalWrite(in2, LOW);
	digitalWrite(in3, LOW);
	digitalWrite(in4, LOW);
}

// This function lets you control speed of the motors
void speedControl() {
	// Turn on motors
	digitalWrite(in1, LOW);
	digitalWrite(in2, HIGH);
	digitalWrite(in3, LOW);
	digitalWrite(in4, HIGH);
	
	// Accelerate from zero to maximum speed
	for (int i = 100; i < 256; i++) {
		analogWrite(enA, i);
		analogWrite(enB, i);
		delay(20);
	}
	
	// Decelerate from maximum speed to zero
	for (int i = 255; i >= 100; --i) {
		analogWrite(enA, i);
		analogWrite(enB, i);
		delay(20);
	}
	
	// Now turn off motors
	digitalWrite(in1, LOW);
	digitalWrite(in2, LOW);
	digitalWrite(in3, LOW);
	digitalWrite(in4, LOW);
  
}


void stop(int time,int speed){
	// Now turn off motors
	digitalWrite(in1, LOW);
	digitalWrite(in2, LOW);
	digitalWrite(in3, LOW);
	digitalWrite(in4, LOW);
  analogWrite(enA, speed);
  analogWrite(enB, speed);
  delay(time);
}

void go_front(int time,int speed){
	// Now turn off motors
	digitalWrite(in1, LOW);
	digitalWrite(in2, HIGH);
	digitalWrite(in3, HIGH);
	digitalWrite(in4, LOW);
	analogWrite(enA, speed);
  analogWrite(enB, speed);
  delay(time);
}


void go_back(int time,int speed){
	// Now turn off motors
	digitalWrite(in1, HIGH);
	digitalWrite(in2, LOW);
	digitalWrite(in3, LOW);
	digitalWrite(in4, HIGH);
	analogWrite(enA, speed);
  analogWrite(enB, speed);
  delay(time);
}

void turn_clockwise(int time,int speed){
	// Now turn off motors
	digitalWrite(in1, HIGH);
	digitalWrite(in2, LOW);
	digitalWrite(in3, HIGH);
	digitalWrite(in4, LOW);
	analogWrite(enA, speed);
  analogWrite(enB, speed);
  delay(time);
}
void turn_counterclockwise(int time,int speed){
	// Now turn off motors
	digitalWrite(in1, LOW);
	digitalWrite(in2, HIGH);
	digitalWrite(in3, LOW);
	digitalWrite(in4, HIGH);
	analogWrite(enA, speed);
  analogWrite(enB, speed);
  delay(time);
}