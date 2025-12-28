
#define rightechoPin 24
#define righttrigPin 25

#define leftechoPin 22
#define lefttrigPin 23

#define frontechoPin 26
#define fronttrigPin 27

#define ENA  2
#define R1  3 
#define R2  4
#define ENB  5
#define L3  6
#define L4  7

int Speed = 200 ;
int slow = 100;

int rightdistance, leftdistance, frontdistance =0;
void setup() {
  pinMode(righttrigPin, OUTPUT); //
  pinMode(rightechoPin, INPUT); 
  pinMode(fronttrigPin, OUTPUT); //
  pinMode(frontechoPin, INPUT);
  pinMode(lefttrigPin, OUTPUT); //
  pinMode(leftechoPin, INPUT);
  pinMode(ENA, OUTPUT);
  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(L3, OUTPUT);
  pinMode(L4, OUTPUT);
  Serial.begin(9600); // // Serial Communication is starting with 9600 of baudrate speed
  Serial.println("Ultrasonic Sensor HC-SR04 Test"); // print some text in Serial Monitor
  Serial.println("with Arduino UNO R3");
}

void Forward()
{
  analogWrite(ENA,Speed);
  digitalWrite(R1, HIGH);
  digitalWrite(R2, LOW);
  digitalWrite(L3, HIGH);
  digitalWrite(L4, LOW);
  analogWrite(ENB,Speed);
  }
  void Backward()
{
  analogWrite(ENA,Speed);
  digitalWrite(R1, LOW);
  digitalWrite(R2, HIGH);
  digitalWrite(L3, LOW);
  digitalWrite(L4, HIGH);
  analogWrite(ENB,Speed);
  }
  void Left()
  {
  analogWrite(ENA,Speed);
  digitalWrite(R1, HIGH);
  digitalWrite(R2, LOW);
  digitalWrite(L3, LOW);
  digitalWrite(L4, HIGH);
  analogWrite(ENB,slow);
    }
  void Right()
  {
  analogWrite(ENA,slow);
  digitalWrite(R1, LOW);
  digitalWrite(R2, HIGH);
  digitalWrite(L3, HIGH);
  digitalWrite(L4, LOW);
  analogWrite(ENB,Speed);
    }
  void Stop()
  {
  digitalWrite(ENA, 0);
  digitalWrite(R1, LOW);
  digitalWrite(R2, LOW);
  digitalWrite(L3, LOW);
  digitalWrite(L4, LOW);
  digitalWrite(ENB, 0);
  }
  
void loop() {
   // front distance check
  checkfrontsensor();
  checkrightsensor();
  checkleftsensor();

  if(leftdistance > 20 && rightdistance < 20 && frontdistance < 25)
  {
    //turn 1
    Stop();
    delay(500);
    Left();
    delay(800);
    }
  else
  {
    Forward();
    }

}
void checkfrontsensor(){
  digitalWrite(fronttrigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin HIGH (ACTIVE) for 10 microseconds
  digitalWrite(fronttrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(fronttrigPin, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  int frontduration = pulseIn(frontechoPin, HIGH);
  // Calculating the distance
  frontdistance = frontduration * 0.034 / 2; // Speed of sound wave divided by 2 (go and back)
  // Displays the distance on the Serial Monitor
  Serial.print("front Distance: ");
  Serial.print(frontdistance);
  Serial.println(" cm");
  }
 void checkrightsensor(){
  digitalWrite(righttrigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin HIGH (ACTIVE) for 10 microseconds
  digitalWrite(righttrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(righttrigPin, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  int rightduration = pulseIn(rightechoPin, HIGH);
  // Calculating the distance
  rightdistance = rightduration * 0.034 / 2; // Speed of sound wave divided by 2 (go and back)
  // Displays the distance on the Serial Monitor
  Serial.print("right Distance: ");
  Serial.print(rightdistance);
  Serial.println(" cm");
  }
 void checkleftsensor(){
  digitalWrite(lefttrigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin HIGH (ACTIVE) for 10 microseconds
  digitalWrite(lefttrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(lefttrigPin, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  int leftduration = pulseIn(leftechoPin, HIGH);
  // Calculating the distance
  leftdistance = leftduration * 0.034 / 2; // Speed of sound wave divided by 2 (go and back)
  // Displays the distance on the Serial Monitor
  Serial.print("left Distance: ");
  Serial.print(leftdistance);
  Serial.println(" cm");
  }
