
#include <ESP32Servo.h>

Servo joint1;

// Hardware configuration
const int SERVO_PIN = 18;
const int MIN_PULSE = 800;
const int MAX_PULSE = 2200;

// Tested operating limits
const int MIN_ANGLE = 10;
const int MAX_ANGLE = 170;

// Filming settings
const int START_DELAY = 5000;
const int STEP_DELAY = 2000;

void setAngle(int angle) {
  joint1.write(angle);

  Serial.print("Command: ");
  Serial.print(angle);
  Serial.println(" degrees");
}

void prepareRecording() {
  Serial.println("Recording sequence starts in 5 seconds...");
  delay(START_DELAY);
}

// Experiment 1: Full operating range
void rangeDemo() {
  setAngle(10);
  prepareRecording();

  setAngle(170);
  delay(3000);

  setAngle(10);
  delay(3000);

  setAngle(90);
}

// Experiment 2: Calibration and hysteresis
void calibrationDemo() {
  setAngle(10);
  prepareRecording();

  for (int angle = 10; angle <= 170; angle += 10) {
    setAngle(angle);
    delay(STEP_DELAY);
  }

  for (int angle = 160; angle >= 10; angle -= 10) {
    setAngle(angle);
    delay(STEP_DELAY);
  }

  setAngle(90);
}

// Experiment 3: Resolution and deadband
void resolutionDemo() {
  // Approach 90 degrees from below
  setAngle(80);
  delay(1000);

  setAngle(90);
  prepareRecording();

  for (int angle = 91; angle <= 100; angle++) {
    setAngle(angle);
    delay(STEP_DELAY);
  }

  for (int angle = 99; angle >= 90; angle--) {
    setAngle(angle);
    delay(STEP_DELAY);
  }
}

void printMenu() {
  Serial.println();
  Serial.println("=== Servo Calibration Station ===");
  Serial.println("10-170 : Manual angle");
  Serial.println("R      : Range demonstration");
  Serial.println("C      : Calibration sweep");
  Serial.println("D      : Resolution demonstration");
  Serial.println("H      : Return to 90 degrees");
  Serial.println("?      : Show menu");
  Serial.println();
}

void setup() {
  Serial.begin(115200);

  joint1.setPeriodHertz(50);
  joint1.attach(SERVO_PIN, MIN_PULSE, MAX_PULSE);

  setAngle(90);
  printMenu();
}

void loop() {
  if (!Serial.available()) {
    return;
  }

  String input = Serial.readStringUntil('\n');
  input.trim();
  input.toUpperCase();

  if (input.length() == 0) {
    return;
  }

  if (input == "R") {
    rangeDemo();
  }
  else if (input == "C") {
    calibrationDemo();
  }
  else if (input == "D") {
    resolutionDemo();
  }
  else if (input == "H") {
    setAngle(90);
  }
  else if (input == "?") {
    printMenu();
  }
  else {
    char* end;
    long angle = strtol(input.c_str(), &end, 10);

    if (*end == '\0' &&
        angle >= MIN_ANGLE &&
        angle <= MAX_ANGLE) {
      setAngle(angle);
    }
    else {
      Serial.println("Invalid command");
    }
  }
}
