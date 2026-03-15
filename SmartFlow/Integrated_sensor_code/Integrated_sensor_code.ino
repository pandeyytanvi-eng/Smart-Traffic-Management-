#include <Servo.h>
#include <LiquidCrystal.h>
#include <SPI.h>
#include <MFRC522.h>
#include <DHT.h>

// -------- Pin Definitions --------
#define DHT_PIN 2
#define DHTTYPE DHT11

#define SMOKE_PIN A0

#define RED_LED 6
#define GREEN_LED 7
#define RELAY_PIN 8

#define RFID_SS_PIN 10
#define RFID_RST_PIN 9

// Ultrasonic Sensors
#define FRONT_TRIG 11
#define FRONT_ECHO 12
#define BACK_TRIG 13
#define BACK_ECHO A1

// Servo Brake
#define SERVO_PIN 3

// LCD
LiquidCrystal lcd(A4, A5, 4, 5, A2, A3);

// -------- Objects --------
Servo brakeServo;
MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);
DHT dht(DHT_PIN, DHTTYPE);

// Emergency RFID UID
byte emergencyUID[4] = {0x4A, 0x00, 0x50, 0xB3};

// Limits
const int smokeLimit = 400;
const float tempLimit = 30.0;
const int obstacleDistance = 10;

void setup() {

  Serial.begin(9600);

  SPI.begin();
  rfid.PCD_Init();

  dht.begin();

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);

  pinMode(BACK_TRIG, OUTPUT);
  pinMode(BACK_ECHO, INPUT);

  brakeServo.attach(SERVO_PIN);
  brakeServo.write(0);

  lcd.begin(16,2);
  lcd.print("SMARTFLOW INIT");
  delay(2000);
  lcd.clear();
}

// -------- Ultrasonic Distance Function --------
long getDistance(int trig,int echo){

  digitalWrite(trig,LOW);
  delayMicroseconds(2);

  digitalWrite(trig,HIGH);
  delayMicroseconds(10);

  digitalWrite(trig,LOW);

  long duration = pulseIn(echo,HIGH);

  long distance = duration * 0.034 / 2;

  return distance;
}

// -------- RFID Check --------
bool emergencyVehicle(){

  if (!rfid.PICC_IsNewCardPresent()) return false;
  if (!rfid.PICC_ReadCardSerial()) return false;

  for(int i=0;i<4;i++){
    if(rfid.uid.uidByte[i] != emergencyUID[i]) return false;
  }

  return true;
}

void loop(){

  long frontDist = getDistance(FRONT_TRIG,FRONT_ECHO);
  long backDist = getDistance(BACK_TRIG,BACK_ECHO);

  float temp = dht.readTemperature();
  int smoke = analogRead(SMOKE_PIN);

  Serial.print("Front: ");
  Serial.print(frontDist);
  Serial.print(" Back: ");
  Serial.print(backDist);
  Serial.print(" Temp: ");
  Serial.print(temp);
  Serial.print(" Smoke: ");
  Serial.println(smoke);

  // -------- Emergency Vehicle --------
  if(emergencyVehicle()){

    lcd.clear();
    lcd.print("Emergency Vehicle");

    digitalWrite(GREEN_LED,HIGH);
    digitalWrite(RED_LED,LOW);
    digitalWrite(RELAY_PIN,LOW);

    brakeServo.write(0);

    delay(4000);
  }

  // -------- ADAS Obstacle Detection --------
  else if(frontDist < obstacleDistance || backDist < obstacleDistance){

    lcd.clear();
    lcd.print("Obstacle Detected");

    brakeServo.write(90);     // Apply Brake
    digitalWrite(RED_LED,HIGH);
    digitalWrite(GREEN_LED,LOW);

    digitalWrite(RELAY_PIN,HIGH);

  }

  // -------- Fire / Disaster Detection --------
  else if(smoke > smokeLimit || temp > tempLimit){

    lcd.clear();
    lcd.print("PSAS ALERT!");

    brakeServo.write(90);

    digitalWrite(RED_LED,HIGH);
    digitalWrite(GREEN_LED,LOW);

    digitalWrite(RELAY_PIN,HIGH);

  }

  // -------- Normal Condition --------
  else{

    lcd.clear();
    lcd.print("System Normal");

    brakeServo.write(0);

    digitalWrite(RED_LED,LOW);
    digitalWrite(GREEN_LED,HIGH);

    digitalWrite(RELAY_PIN,LOW);

  }

  delay(500);
} 