#include <WiFi.h>
#include <WiFiClient.h>

// Define Pins
const int irSensor1 = 2;
const int irSensor2 = 3;
const int redLED = 8;
const int yellowLED = 9;
const int greenLED = 10;

// Wi-Fi Credentials
const char* ssid = "Your_SSID";
const char* password = "Your_PASSWORD";

WiFiServer server(80);
String signalStatus = "RED";

void setup() {
  Serial.begin(9600);
  pinMode(irSensor1, INPUT);
  pinMode(irSensor2, INPUT);
  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  server.begin();
}

void loop() {
  // Read IR sensor values
  int sensor1 = digitalRead(irSensor1);
  int sensor2 = digitalRead(irSensor2);

  // Logic for traffic light
  if (sensor1 == LOW && sensor2 == LOW) {
    signalStatus = "YELLOW";
    setLights(LOW, HIGH, LOW);
  } else if (sensor1 == HIGH || sensor2 == HIGH) {
    signalStatus = "GREEN";
    setLights(LOW, LOW, HIGH);
  } else {
    signalStatus = "RED";
    setLights(HIGH, LOW, LOW);
  }

  // Send signal status to car
  WiFiClient client = server.available();
  if (client) {
    client.println(signalStatus);
    delay(100);
  }
}

// Function to set lights
void setLights(int red, int yellow, int green) {
  digitalWrite(redLED, red);
  digitalWrite(yellowLED, yellow);
  digitalWrite(greenLED, green);
}
