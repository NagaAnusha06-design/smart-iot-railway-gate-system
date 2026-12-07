#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gateServo;

// IR Sensor
#define IR_SENSOR 27

// Ultrasonic Sensor 1
#define TRIG1 4
#define ECHO1 5

// Ultrasonic Sensor 2
#define TRIG2 18
#define ECHO2 19

// Servo
#define SERVO_PIN 13

// LEDs
#define RED_LED 25
#define GREEN_LED 26

// Buzzer
#define BUZZER 14

long duration;
int distance1;
int distance2;

bool gateClosed = false;

// Function to measure distance
int getDistance(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  int distance = duration * 0.034 / 2;

  return distance;
}

void setup()
{
  Serial.begin(115200);

  pinMode(IR_SENSOR, INPUT);

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);

  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  gateServo.attach(SERVO_PIN);

  lcd.init();
  lcd.backlight();

  gateServo.write(0); // Gate Open

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("GATE OPEN");
  lcd.setCursor(0,1);
  lcd.print("SYSTEM READY");
}
void loop()
{
  // IR Sensor Detection
  if (digitalRead(IR_SENSOR) == LOW)
  {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("TRAIN DETECTED");
    lcd.setCursor(0,1);
    lcd.print("WAIT...");
    delay(1000);
  }

  // Read Distances
  distance1 = getDistance(TRIG1, ECHO1);
  distance2 = getDistance(TRIG2, ECHO2);

  Serial.print("S1: ");
  Serial.print(distance1);
  Serial.print(" cm  ");

  Serial.print("S2: ");
  Serial.print(distance2);
  Serial.println(" cm");

  // Train Approaching
  if(distance1 > 0 && distance1 < 20 && !gateClosed)
  {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("TRAIN ARRIVE");
    lcd.setCursor(0,1);
    lcd.print("GATE CLOSING");

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);

    gateServo.write(90);

    delay(3000);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("GATE CLOSED");
    lcd.setCursor(0,1);
    lcd.print("PLEASE WAIT");

    gateClosed = true;
  }

  // Train Passed
  if(distance2 > 0 && distance2 < 20 && gateClosed)
  {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("TRAIN PASSED");
    lcd.setCursor(0,1);
    lcd.print("GATE OPENING");

    gateServo.write(0);

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);

    delay(3000);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("GATE OPEN");
    lcd.setCursor(0,1);
    lcd.print("SYSTEM READY");

    gateClosed = false;
  }

  delay(200);
}
