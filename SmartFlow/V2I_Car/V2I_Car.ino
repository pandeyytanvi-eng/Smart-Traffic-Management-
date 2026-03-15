#include <WiFi.h>
#include <ESP32Servo.h>

// Wi-Fi Credentials
const char* ssid = "Your_SSID";
const char* password = "Your_PASSWORD";

// Server IP and Port
const char* host = "192.168.1.100"; // Replace with your server IP
const uint16_t port = 80;

Servo brakeServo;
WiFiClient client;

void setup() {
  Serial.begin(9600);
  brakeServo.attach(13);
  brakeServo.write(0); // No brake initially

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
}

void loop() {
  if (client.connect(host, port)) {
    Serial.println("Connected to Server");
    String line = client.readStringUntil('\n');
    Serial.print("Signal Received: ");
    Serial.println(line);

    // Automated Braking Logic
    if (line.indexOf("RED") >= 0) {
      brakeServo.write(90); // Apply brake
      Serial.println("Brake Applied");
    } else if (line.indexOf("GREEN") >= 0) {
      brakeServo.write(0); // Release brake
      Serial.println("Brake Released");
    } else if (line.indexOf("YELLOW") >= 0) {
      brakeServo.write(45); // Partial brake or slow down
      Serial.println("Slowing Down");
    }
    delay(2000);
  }
  client.stop();
}
