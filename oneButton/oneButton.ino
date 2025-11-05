int ButtonValue = 0 ;

int Button = D8;
int LED = D7;

void setup() {

  pinMode(Button, INPUT);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  ButtonValue = digitalRead(Button);

  if(ButtonValue !=0){
    digitalWrite(LED,HIGH);
    
  }
  else {
    digitalWrite(LED,LOW);
  }
  Serial.println(ButtonValue);
  delay(100);               // wait for a second
}
