#define ENA 9
#define ENB 10
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5


#define TRIG_FRONT 6
#define ECHO_FRONT 7
#define TRIG_LEFT 8
#define ECHO_LEFT 11
#define TRIG_RIGHT 12
#define ECHO_RIGHT 13

#define THRESHOLD_DISTANCE 20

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
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  pinMode(TRIG_FRONT, OUTPUT);
  pinMode(ECHO_FRONT, INPUT);
  pinMode(TRIG_LEFT, OUTPUT);
  pinMode(ECHO_LEFT, INPUT);
  pinMode(TRIG_RIGHT, OUTPUT);
  pinMode(ECHO_RIGHT, INPUT);
  
  
  Serial.begin(9600);
}

void loop() {
  
  long distanceFront = getDistance(TRIG_FRONT, ECHO_FRONT);
  long distanceLeft = getDistance(TRIG_LEFT, ECHO_LEFT);
  long distanceRight = getDistance(TRIG_RIGHT, ECHO_RIGHT);
  
  
  Serial.print("Front: ");
  Serial.print(distanceFront);
  Serial.print(" cm, Left: ");
  Serial.print(distanceLeft);
  Serial.print(" cm, Right: ");
  Serial.println(distanceRight);
  
  
  if (distanceFront > THRESHOLD_DISTANCE && distanceLeft > THRESHOLD_DISTANCE && distanceRight > THRESHOLD_DISTANCE) {
    
    moveForward();
  } else if (distanceFront <= THRESHOLD_DISTANCE) {
    // If there's an obstacle in front, decide based on left and right distances
    if (distanceLeft > THRESHOLD_DISTANCE && distanceRight > THRESHOLD_DISTANCE) {
      // If both sides are clear, choose the more spacious side
      if (distanceLeft > distanceRight) {
        turnLeft();
      } else {
        turnRight();
      }
    } else if (distanceLeft > THRESHOLD_DISTANCE) {
      // Turn left if the left path is clear
      turnLeft();
    } else if (distanceRight > THRESHOLD_DISTANCE) {
      // Turn right if the right path is clear
      turnRight();
    } else {
      
      moveBackward();
      delay(500);  // Move backward for a short time
      turnRight(); // Or turnLeft(), based on preference
      delay(500);  // Turn for a short time
    }
  } else if (distanceLeft <= THRESHOLD_DISTANCE) {
    // If there's an obstacle on the left and not on the right, turn right
    turnRight();
  } else if (distanceRight <= THRESHOLD_DISTANCE) {
    // If there's an obstacle on the right and not on the left, turn left
    turnLeft();
  } else {
    
    stopMovement();
  }
  
  delay(100);
}
