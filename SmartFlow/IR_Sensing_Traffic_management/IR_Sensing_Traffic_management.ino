// IR-based Smart Traffic Management System

// Define sensor and LED pins
const int irSensor1 = 2;     // IR Sensor for Lane 1
const int irSensor2 = 3;     // IR Sensor for Lane 2
const int redLED = 8;
const int yellowLED = 9;
const int greenLED = 10;

void setup() {
  // Initialize serial monitor
  Serial.begin(9600);

  // Define pin modes
  pinMode(irSensor1, INPUT);
  pinMode(irSensor2, INPUT);
  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
}

void loop() {
  // Read sensor values
  int sensor1State = digitalRead(irSensor1);
  int sensor2State = digitalRead(irSensor2);

  Serial.print("Sensor 1: ");
  Serial.print(sensor1State);
  Serial.print(" | Sensor 2: ");
  Serial.println(sensor2State);

  // Traffic logic based on sensor readings
  if (sensor1State == LOW && sensor2State == LOW) {
    // No vehicles detected — Yellow for caution
    setLights(0, 1, 0);
    delay(3000); 
  } 
  else if (sensor1State == HIGH && sensor2State == LOW) {
    // Traffic in Lane 1 — Green for 5 seconds
    setLights(0, 0, 1);
    delay(5000);
    setLights(0, 1, 0);  // Yellow before red
    delay(2000);
    setLights(1, 0, 0);
    delay(3000);
  } 
  else if (sensor2State == HIGH && sensor1State == LOW) {
    // Traffic in Lane 2 — Green for 5 seconds
    setLights(0, 0, 1);
    delay(5000);
    setLights(0, 1, 0);  // Yellow before red
    delay(2000);
    setLights(1, 0, 0);
    delay(3000);
  } 
  else if (sensor1State == HIGH && sensor2State == HIGH) {
    // Traffic in both lanes — Alternate green lights
    Serial.println("High Traffic in Both Lanes - Alternating...");
    
    // Lane 1
    setLights(0, 0, 1);
    delay(5000);
    setLights(0, 1, 0);
    delay(2000);
    setLights(1, 0, 0);
    delay(3000);

    // Lane 2
    setLights(0, 0, 1);
    delay(5000);
    setLights(0, 1, 0);
    delay(2000);
    setLights(1, 0, 0);
    delay(3000);
  }
}

// Function to control lights
void setLights(int red, int yellow, int green) {
  digitalWrite(redLED, red);
  digitalWrite(yellowLED, yellow);
  digitalWrite(greenLED, green);
}
