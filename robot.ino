#include <AFMotor.h>
#include <Servo.h>

// ------------------ Motors ------------------
AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);

// ------------------ Servo ------------------
Servo myservo;

// ------------------ Ultrasonic Pins ------------------
#define trigPin 6
#define echoPin 7

// ------------------ Speaker ------------------
#define speaker 8

long duration;
int distance;
int threshold = 15; // obstacle limit (cm)

// ----------- Motor Functions ------------
void setAllSpeeds(int spd) {
  motor1.setSpeed(spd);
  motor2.setSpeed(spd);
  motor3.setSpeed(spd);
  motor4.setSpeed(spd);
}

void stopAll() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

void forward() {
  setAllSpeeds(200);
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void backward() {
  setAllSpeeds(200);
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void leftTurn() {
  setAllSpeeds(200);
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void rightTurn() {
  setAllSpeeds(200);
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

// ------------------ Read Ultrasonic Sensor ------------------
int readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2;
}

// ------------------ Setup ------------------
void setup() {
  Serial.begin(9600);

  myservo.attach(9);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(speaker, OUTPUT);

  stopAll();
}

// ------------------ Main Loop ------------------
void loop() {
  int leftDistance, centerDistance, rightDistance;

  // -------- Check Center ---------
  myservo.write(90);
  delay(300);
  centerDistance = readDistance();

  Serial.print("Center: ");
  Serial.println(centerDistance);

  if (centerDistance > threshold) {
    noTone(speaker);
    forward();
  } else {
    stopAll();
    tone(speaker, 1000); // beep

    // -------- Scan Left --------
    myservo.write(0);
    delay(300);
    leftDistance = readDistance();
    Serial.print("Left: ");
    Serial.println(leftDistance);

    // -------- Scan Right --------
    myservo.write(180);
    delay(300);
    rightDistance = readDistance();
    Serial.print("Right: ");
    Serial.println(rightDistance);

    // -------- Make Decision --------
    if (leftDistance > rightDistance && leftDistance > threshold) {
      Serial.println("Turning Left");
      leftTurn();
      delay(500);
    }
    else if (rightDistance > threshold) {
      Serial.println("Turning Right");
      rightTurn();
      delay(500);
    }
    else {
      Serial.println("STOP – No clear path");
      stopAll();
      delay(500);
    }
  }

  delay(150);
}
