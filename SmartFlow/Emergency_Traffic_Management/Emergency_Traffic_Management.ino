// Include necessary libraries
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

// Define pins
#define DHTPIN 2
#define DHTTYPE DHT11
#define SMOKE_PIN A0
#define BUZZER 8
#define RED_LED 6
#define GREEN_LED 7
#define SS_PIN 10
#define RST_PIN 9

// Initialize modules
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 mfrc522(SS_PIN, RST_PIN);

// Define limits
const int smokeLimit = 400;
const float tempLimit = 30.0;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(SMOKE_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  lcd.print("System Initializing");
  delay(2000);
  lcd.clear();
}

void loop() {
  int smokeValue = analogRead(SMOKE_PIN);
  float tempValue = dht.readTemperature();

  Serial.print("Smoke: ");
  Serial.print(smokeValue);
  Serial.print(" | Temp: ");
  Serial.println(tempValue);

  // Check sensor limits
  if (smokeValue > smokeLimit || tempValue > tempLimit) {
    alert();
  } else {
    normalState();
  }

  // Check for RFID
  if (checkRFID()) {
    emergencyState();
  }

  delay(2000);
}

void alert() {
  digitalWrite(BUZZER, HIGH);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);
  lcd.clear();
  lcd.print("ALERT: Limit Exceed");
  Serial.println("ALERT: Limit Exceed");
}

void normalState() {
  digitalWrite(BUZZER, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  lcd.clear();
  lcd.print("Status: Normal");
  Serial.println("Status: Normal");
}

void emergencyState() {
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
  lcd.clear();
  lcd.print("Emergency Vehicle");
  Serial.println("Emergency Vehicle Access");
  delay(5000);
}

bool checkRFID() {
  if ( ! mfrc522.PICC_IsNewCardPresent()) return false;
  if ( ! mfrc522.PICC_ReadCardSerial()) return false;

  String UID = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    UID += String(mfrc522.uid.uidByte[i], HEX);
  }

  Serial.print("Card UID: ");
  Serial.println(UID);

  if (UID == "4a0050b3") { // UID: 4A 00 50 B3
    return true;
  }
  return false;
}
