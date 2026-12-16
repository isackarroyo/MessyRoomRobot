#include <Servo.h>

// Pins Assignment
const int LEFT_SERVO_PIN  = 12;
const int RIGHT_SERVO_PIN = 13;
const int QTI_LEFT  = 11;
const int QTI_RIGHT = 10;
const int S0 = 9, S1 = 8, S2 = 6, S3 = 7, OUT_PIN = 5;
const int LED_OPPONENT   = 2;
const int SIG_PIN        = 3;
const int SCAN_SERVO_PIN = 4;
const int LED_ACTIVE     = A2; 

// QTI thresholds
const int THRESH_L = 250;
const int THRESH_R = 370;

// Drive
const int LEFT_NEUTRAL  = 1500;
const int RIGHT_NEUTRAL = 1500;
const int OFFSET = 100;

// Color
const int RED  = 1;
const int BLUE = 2;
const int DEFAULT_HOME = RED;
const float RED_REF[3]  = {235, 487, 393};
const float BLUE_REF[3] = {280, 254, 179};
const float MAX_DIST = 0.06;

// Timings (ms) 
const unsigned long START_DELAY_MS = 3000;
const unsigned long MATCH_MS       = 60000;
const unsigned long SWEEP_EVERY_MS = 4000;
const int SWEEP_TURN_MS    = 250;

// Border reverse
const int BACKUP_MS        = 800;
const int SIDE_BACKUP_MS   = 500;

// Border pivot
const int PIVOT_MIN_MS   = 400;
const int PIVOT_MAX_MS   = 1200;
const int PIVOT_EXTRA_MS = 150;

// Opponent-color reverse and pivot
const int OPP_REVERSE_MIN_MS = 500;
const int OPP_REVERSE_MAX_MS = 2500;
const int OPP_EXTRA_MS       = 500;
const int OPP_PIVOT_MS       = 350;

// Accessory settings
const int SCAN_MIN_ANGLE = 60;
const int SCAN_MAX_ANGLE = 120;
const int SCAN_STEP      = 5;
const unsigned long SCAN_STEP_MS = 50;
const int NEAR_CM = 30;
const int LOST_COUNT = 5;                 // misses before resuming sweep
const unsigned long ECHO_TIMEOUT_US = 4000;

Servo leftServo;
Servo rightServo;
Servo scanServo;
int homeColor = DEFAULT_HOME;
int opponentCount = 0;
unsigned long lastSweep = 0;
unsigned long matchStart = 0;

int scanAngle = 90;
int scanDir = 1;
unsigned long lastScanStep = 0;
bool accessoryReady = false;
bool targetLocked = false;
int missCount = 0;

long readQTI(int pin) {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, HIGH);
  delayMicroseconds(10);
  pinMode(pin, INPUT);
  long t = micros();
  while (digitalRead(pin) == HIGH && micros() - t < 3000) {}
  return micros() - t;
}

unsigned long readColor(bool s2, bool s3) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(20);
  return pulseIn(OUT_PIN, LOW, 50000);
}

float fracDist(const float ref[3], float r, float g, float b) {
  float rs = ref[0] + ref[1] + ref[2];
  float cs = r + g + b;
  return fabs(r / cs - ref[0] / rs) +
         fabs(g / cs - ref[1] / rs) +
         fabs(b / cs - ref[2] / rs);
}

int detectColor() {
  float r = readColor(LOW, LOW);
  float g = readColor(HIGH, HIGH);
  float b = readColor(LOW, HIGH);
  if (r == 0 || g == 0 || b == 0) return 0;

  float dRed  = fracDist(RED_REF, r, g, b);
  float dBlue = fracDist(BLUE_REF, r, g, b);

  if (dRed < dBlue && dRed < MAX_DIST) return RED;
  if (dBlue < dRed && dBlue < MAX_DIST) return BLUE;
  return 0;
}

void drive(int leftDir, int rightDir) {
  leftServo.writeMicroseconds(LEFT_NEUTRAL - leftDir * OFFSET);
  rightServo.writeMicroseconds(RIGHT_NEUTRAL + rightDir * OFFSET);
}

void stopRobot() {
  drive(0, 0);
}

void pivotRandom(int ms) {
  if (random(2) == 0) drive(-1, 1);
  else drive(1, -1);
  delay(ms);
}

void pivotUntilClear(int leftDir, int rightDir) {
  drive(leftDir, rightDir);
  unsigned long t = millis();
  while (millis() - t < PIVOT_MAX_MS) {
    if (millis() - t >= PIVOT_MIN_MS) {
      bool lb = readQTI(QTI_LEFT)  > THRESH_L;
      bool rb = readQTI(QTI_RIGHT) > THRESH_R;
      if (!lb && !rb) break;
    }
  }
  delay(PIVOT_EXTRA_MS);
}

void reverseFromOpponent() {
  drive(-1, -1);
  unsigned long t = millis();
  while (millis() - t < OPP_REVERSE_MAX_MS) {
    if (millis() - t >= OPP_REVERSE_MIN_MS) {
      if (detectColor() == homeColor) break;
    }
  }
  delay(OPP_EXTRA_MS);
  pivotRandom(OPP_PIVOT_MS);
}

// Display functions
long readDistanceCm() {
  pinMode(SIG_PIN, OUTPUT);
  digitalWrite(SIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(SIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(SIG_PIN, LOW);
  pinMode(SIG_PIN, INPUT);
  long d = pulseIn(SIG_PIN, HIGH, ECHO_TIMEOUT_US);
  if (d == 0) return 999;
  return d * 0.034 / 2;
}

void accessoryUpdate() {
  if (!accessoryReady) return;
  if (millis() - lastScanStep < SCAN_STEP_MS) return;
  lastScanStep = millis();

  long cm = readDistanceCm();

  if (cm < NEAR_CM) {
    targetLocked = true;
    missCount = 0;
    digitalWrite(LED_OPPONENT, HIGH);
    return;
  }

  if (targetLocked) {
    missCount++;
    if (missCount < LOST_COUNT) return;
    targetLocked = false;
    digitalWrite(LED_OPPONENT, LOW);
  }

  scanAngle += scanDir * SCAN_STEP;
  if (scanAngle >= SCAN_MAX_ANGLE) { scanAngle = SCAN_MAX_ANGLE; scanDir = -1; }
  if (scanAngle <= SCAN_MIN_ANGLE) { scanAngle = SCAN_MIN_ANGLE; scanDir = 1; }
  scanServo.write(scanAngle);
}

void accessoryOff() {
  scanServo.write(90);
  digitalWrite(LED_OPPONENT, LOW);
  digitalWrite(LED_ACTIVE, LOW);
}

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A0));

  leftServo.attach(LEFT_SERVO_PIN);
  rightServo.attach(RIGHT_SERVO_PIN);

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT_PIN, INPUT);
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  stopRobot();

  int redVotes = 0, blueVotes = 0;
  unsigned long start = millis();
  while (millis() - start < START_DELAY_MS) {
    int c = detectColor();
    if (c == RED) redVotes++;
    if (c == BLUE) blueVotes++;
  }
  if (redVotes > blueVotes) homeColor = RED;
  else if (blueVotes > redVotes) homeColor = BLUE;

  Serial.print("Home: ");
  Serial.println(homeColor == RED ? "RED" : "BLUE");

  pinMode(LED_OPPONENT, OUTPUT);
  pinMode(LED_ACTIVE, OUTPUT);
  scanServo.attach(SCAN_SERVO_PIN);
  scanServo.write(90);
  digitalWrite(LED_ACTIVE, HIGH);
  accessoryReady = true;

  matchStart = millis();
  lastSweep = millis();
}

void loop() {
  if (millis() - matchStart > MATCH_MS) {
    stopRobot();
    accessoryOff();
    while (true) {}
  }

  bool leftBlack  = readQTI(QTI_LEFT)  > THRESH_L;
  bool rightBlack = readQTI(QTI_RIGHT) > THRESH_R;

  if (leftBlack && rightBlack) {
    Serial.println("BOTH BLACK");
    drive(-1, -1);
    delay(BACKUP_MS);
    pivotUntilClear(-1, 1);
    opponentCount = 0;
    return;
  }
  if (leftBlack) {
    Serial.println("LEFT BLACK");
    drive(-1, -1);
    delay(SIDE_BACKUP_MS);
    pivotUntilClear(1, -1);
    opponentCount = 0;
    return;
  }
  if (rightBlack) {
    Serial.println("RIGHT BLACK");
    drive(-1, -1);
    delay(SIDE_BACKUP_MS);
    pivotUntilClear(-1, 1);
    opponentCount = 0;
    return;
  }

  int c = detectColor();
  if (c != 0 && c != homeColor) opponentCount++;
  else opponentCount = 0;

  if (opponentCount >= 2) {
    Serial.println("OPPONENT COLOR");
    reverseFromOpponent();
    opponentCount = 0;
    return;
  }

  if (millis() - lastSweep > SWEEP_EVERY_MS) {
    Serial.println("SWEEP");
    pivotRandom(SWEEP_TURN_MS);
    lastSweep = millis();
  }
  drive(1, 1);

  accessoryUpdate();
}
