#include <Servo.h>

Servo index_servo;  // create servo object to control a servo
int index_pos = 0;    // variable to store the servo position
Servo middle_servo;  // create servo object to control a servo
int middle_pos = 0;    // variable to store the servo position
Servo ring_servo;  // create servo object to control a servo
int ring_pos = 0;    // variable to store the servo position
Servo little_servo;  // create servo object to control a servo
int little_pos = 0;    // variable to store the servo position
Servo thumb1_servo;  // create servo object to control a servo
int thumb1_pos = 0;    // variable to store the servo position
Servo thumb2_servo;  // create servo object to control a servo
int thumb2_pos = 0;    // variable to store the servo position

float  val_index;
float  val_middle;
float  val_ring;
float  val_little;
float  val_thumb1;
float  val_thumb2;\
int final_value;


void setup() {
  index_servo.attach(19);  // attaches the servo on pin 13 to the servo object
  middle_servo.attach(5);  // attaches the servo on pin 13 to the servo object
  ring_servo.attach(16);  // attaches the servo on pin 13 to the servo object
  little_servo.attach(18);  // attaches the servo on pin 13 to the servo object
  thumb1_servo.attach(17);  // attaches the servo on pin 13 to the servo object
  thumb2_servo.attach(4);  // attaches the servo on pin 13 to the servo object

  final_value = 0;

  index_pos = final_value;
  middle_pos = final_value;
  ring_pos = final_value;
  little_pos = final_value;
  thumb1_pos = final_value;
}


/*
void loop() {
  myservo.write(0);              // pos = 0 : winded, pos = 180 : straight and release
}
*/

void loops() {
    index_pos = final_value;
  middle_pos = final_value;
  ring_pos = final_value;
  little_pos = final_value;
  thumb1_pos = final_value;
  index_servo.write(index_pos);  // tell servo to go to position in variable 'pos'
  delay(15);           // waits 15ms for the servo to reach the position
  middle_servo.write(middle_pos);  // tell servo to go to position in variable 'pos'
  delay(15);           // waits 15ms for the servo to reach the position
  ring_servo.write(ring_pos);  // tell servo to go to position in variable 'pos'
  delay(15);           // waits 15ms for the servo to reach the position
  little_servo.write(little_pos);  // tell servo to go to position in variable 'pos'
  delay(15);           // waits 15ms for the servo to reach the position
  thumb1_servo.write(thumb1_pos);  // tell servo to go to position in variable 'pos'
  delay(15);           // waits 15ms for the servo to reach the position

}

void loop() {
  
  for (final_value = 0; final_value <= 180; final_value += 1) {  // goes from 0 degrees to 180 degrees
    // in steps of 1 degree
    index_pos = final_value;
    middle_pos = final_value;
    ring_pos = final_value;
    little_pos = final_value;
    thumb1_pos = final_value;
    index_servo.write(index_pos);  // tell servo to go to position in variable 'pos'

    middle_servo.write(middle_pos);  // tell servo to go to position in variable 'pos'

    ring_servo.write(ring_pos);  // tell servo to go to position in variable 'pos'

    little_servo.write(little_pos);  // tell servo to go to position in variable 'pos'

    thumb1_servo.write(thumb1_pos);  // tell servo to go to position in variable 'pos'
    delay(10);           // waits 15ms for the servo to reach the position
  }
  delay(500);

  for (final_value = 180; final_value >= 0; final_value -= 1) {  // goes from 0 degrees to 180 degrees
    // in steps of 1 degree
    index_pos = final_value;
    middle_pos = final_value;
    ring_pos = final_value;
    little_pos = final_value;
    thumb1_pos = final_value;
    index_servo.write(index_pos);  // tell servo to go to position in variable 'pos'
    
    middle_servo.write(middle_pos);  // tell servo to go to position in variable 'pos'
   
    ring_servo.write(ring_pos);  // tell servo to go to position in variable 'pos'
   
    little_servo.write(little_pos);  // tell servo to go to position in variable 'pos'

    thumb1_servo.write(thumb1_pos);  // tell servo to go to position in variable 'pos'
    delay(15);           // waits 15ms for the servo to reach the position
  }
  delay(500);
}

