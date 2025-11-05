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
// angular.z = ??


// x meter/sec = 100/x
float linear_x = 0.0;
float angular_z_rad = -12.2 ; // 0.2 83sec per 10 rev,,, 0.32: 29.5 sec per 10 round  1 = 6.6 rad per sec . 0.32 = 2.13, 0.1 = 0.66 rad/sec ... 0.1515
float angular_z = 0;  

float left_wheel = 0.0;
float right_wheel = 0.0; 

// Motor A connections
int enA = 9;
int in1 = 8;
int in2 = 7;
// Motor B connections
int enB = 3;
int in3 = 5;
int in4 = 4;

void setup(){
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
void loop(){
  angular_z = angular_z_rad/6.6;
  left_wheel = linear_x - angular_z;
  right_wheel = linear_x + angular_z;
  

  if(left_wheel>0 and right_wheel>0){
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  } 
  else if(left_wheel<0 and right_wheel<0){
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  } 
  else if(left_wheel>0 and right_wheel<0){
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  } 
  else if(left_wheel<0 and right_wheel>0){
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  } 
  else if(left_wheel==0 and right_wheel==0){
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
  } 
  max_cut();
  analogWrite(enA, abs(left_wheel)*796.875);
	analogWrite(enB, abs(right_wheel)*796.875);
}

void max_cut(){
  if(left_wheel>0.32){
    left_wheel = 0.32;
  }
  else if(left_wheel<-0.32){
    left_wheel = -0.32;
  } 
  else if(right_wheel>0.32){
    right_wheel = 0.32;
  }      
  else if(right_wheel<-0.32){
    right_wheel = -0.32;
  } 
} 