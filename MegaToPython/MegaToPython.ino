float x=1;
float y=2;
float z=3;
int DL = 100;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  
}

void loop() {
  // put your main code here, to run repeatedly:
  x=x+2;
  y=y+5.333;
  z=z+4;
  Serial.print(x);
  Serial.print(",");
  Serial.print(y);
  Serial.print(",");
  Serial.println(z);
  delay(DL);
}
