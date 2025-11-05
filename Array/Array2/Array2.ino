int gyroCal[16] = {11,5,4,9,4,5,67,3,7,7,34,34,5,2};
float accCal[16] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0};
float accCalX[16];
int someValue;
char arrayFour[6] = {"hello"};
int i = 0;

int const JOYSTICK_AXIS_X = A0;
int const JOYSTICK_AXIS_Y = A1;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(19200);
  Serial.println("Moon JoyStick is ready!");
}

void loop() {
  // put your main code here, to run repeatedly:
  for(int i=0; i <=15; i++)
  {
    accCal[i] =  analogRead(JOYSTICK_AXIS_X);
    delay(10);
    for(int j = 0; j <= 15; j++)
    {
      Serial.print(accCal[j]);
      Serial.print(", ");
    }
    Serial.println("");
  }
  for(int i=14; i >=1; i--)
  {
    accCal[i] =  analogRead(JOYSTICK_AXIS_X);
    delay(10);
    for(int j = 0; j <= 15; j++)
    {
      Serial.print(accCal[j]);
      Serial.print(", ");
    }
    Serial.println("");
  
  //Serial.print("\tX="),Serial.print(analogRead(JOYSTICK_AXIS_X));
  //Serial.print("    , ");
  //Serial.print("\tY="),Serial.println(analogRead(JOYSTICK_AXIS_Y)); 
  }
}
