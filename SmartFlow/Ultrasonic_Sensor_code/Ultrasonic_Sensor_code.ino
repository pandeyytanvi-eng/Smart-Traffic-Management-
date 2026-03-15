// ADAS + V2I Concept Code
// 2 Ultrasonic Sensors + Red/Green LED

// Front Sensor
#define TRIG_FRONT 2
#define ECHO_FRONT 3

// Back Sensor
#define TRIG_BACK 4
#define ECHO_BACK 5

// Traffic Signal LEDs
#define RED_LED 6
#define GREEN_LED 7

// Car Motor Control (simulate stop)
#define MOTOR_PIN 8

long duration;
int distanceFront;
int distanceBack;

int safeDistance = 15; // cm

void setup() {

  Serial.begin(9600);

  pinMode(TRIG_FRONT, OUTPUT);
  pinMode(ECHO_FRONT, INPUT);

  pinMode(TRIG_BACK, OUTPUT);
  pinMode(ECHO_BACK, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  pinMode(MOTOR_PIN, OUTPUT);

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(MOTOR_PIN, HIGH); // Car moving
}

void loop() {

  distanceFront = getDistance(TRIG_FRONT, ECHO_FRONT);
  distanceBack = getDistance(TRIG_BACK, ECHO_BACK);

  Serial.print("Front Distance: ");
  Serial.print(distanceFront);
  Serial.print(" cm | Back Distance: ");
  Serial.println(distanceBack);

  // ADAS logic
  if (distanceFront < safeDistance || distanceBack < safeDistance) {

    // Brake condition
    Serial.println("Obstacle detected - Brake Applied");

    digitalWrite(RED_LED, HIGH);   // V2I Red Signal
    digitalWrite(GREEN_LED, LOW);

    digitalWrite(MOTOR_PIN, LOW);  // Stop car

  }

  else {

    // Safe condition
    Serial.println("Safe Distance - Car Moving");

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);

    digitalWrite(MOTOR_PIN, HIGH); // Move car

  }

  delay(200);
}


// Ultrasonic Distance Function
int getDistance(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  int distance = duration * 0.034 / 2;

  return distance;
}
