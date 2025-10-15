// Define Motor Pins
#define ENA 9
#define ENB 10
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5

// Define Ultrasonic Sensor Pins
#define TRIG_FRONT 6
#define ECHO_FRONT 7
#define TRIG_LEFT 8
#define ECHO_LEFT 11
#define TRIG_RIGHT 12
#define ECHO_RIGHT 13

// Define the distance threshold in cm
#define THRESHOLD_DISTANCE 20

// Function to get distance from an ultrasonic sensor
long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2;
  
  return distance;
}

// Motor Control Functions
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

void stopMovement() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void setup() {
  // Initialize motor control pins
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Initialize ultrasonic sensor pins
  pinMode(TRIG_FRONT, OUTPUT);
  pinMode(ECHO_FRONT, INPUT);
  pinMode(TRIG_LEFT, OUTPUT);
  pinMode(ECHO_LEFT, INPUT);
  pinMode(TRIG_RIGHT, OUTPUT);
  pinMode(ECHO_RIGHT, INPUT);
  
  // Start Serial Monitor
  Serial.begin(9600);
}

void loop() {
  long distanceFront = getDistance(TRIG_FRONT, ECHO_FRONT);
  long distanceLeft = getDistance(TRIG_LEFT, ECHO_LEFT);
  long distanceRight = getDistance(TRIG_RIGHT, ECHO_RIGHT);
  
  // Print distances for debugging
  Serial.print("Front: ");
  Serial.print(distanceFront);
  Serial.print(" cm, Left: ");
  Serial.print(distanceLeft);
  Serial.print(" cm, Right: ");
  Serial.println(distanceRight);
  
  // Obstacle Avoidance Logic
  if (distanceFront > THRESHOLD_DISTANCE) {
    // Move forward if the path is clear
    moveForward();
  } else if (distanceFront <= THRESHOLD_DISTANCE && distanceLeft <= THRESHOLD_DISTANCE && distanceRight <= THRESHOLD_DISTANCE) {
    // If all sensors detect obstacles, move backward and then turn around
    moveBackward();
    delay(500);  // Move backward for a short time
    turnRight(); // Or turnLeft(), based on preference
    delay(500);  // Turn for a short time
  } else if (distanceLeft > THRESHOLD_DISTANCE && distanceLeft > distanceRight) {
    // Turn left if the left path is clear and more spacious
    turnLeft();
  } else if (distanceRight > THRESHOLD_DISTANCE) {
    // Turn right if the right path is clear
    turnRight();
  } else {
    // If no clear path, stop
    stopMovement();
  }
  
  delay(100);
}
