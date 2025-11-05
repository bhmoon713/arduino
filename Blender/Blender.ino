String CommandFromPC;
const int trigPin = 2;
const int echoPin = 3;
float duration, distance;


void setup() {
  // put your setup code here, to run once:
  CommandFromPC = "";
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(Serial.available()>0)
  {
    CommandFromPC = Serial.readStringUntil('\n');
    if(CommandFromPC == "Hello Arduino"){
      Serial.println("What is hy Bidding My Master");
    } else if (CommandFromPC =="Get Distance") {
      digitalWrite(trigPin, LOW);
      digitalWrite(trigPin, LOW);
      delayMicroseconds(2);
      digitalWrite(trigPin, HIGH);
      delayMicroseconds(10);
      digitalWrite(trigPin, LOW);
      duration = pulseIn(echoPin, HIGH);
      distance = (duration*.0343)/2;
      Serial.println(distance);
    }
  }
 }
