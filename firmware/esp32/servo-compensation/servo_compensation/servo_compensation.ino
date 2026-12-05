#include <ESP32Servo.h>
#include "calibration.h"
#include "validation.h"
#include "timing-test.h"

Servo joint1;

// Hardware configuration
const int SERVO_PIN = 18;
const int PWM_FREQUENCY = 50;

// Original PWM mapping
const int PULSE_MIN = 800;
const int PULSE_MAX = 2200;
const int PULSE_ZERO = 1500;

// Conservative pulse limits within tested range
const int SAFE_PULSE_MIN = 878;
const int SAFE_PULSE_MAX = 2122;

const float PULSE_PER_DEGREE =
    (PULSE_MAX - PULSE_MIN) / 180.0f;

// Start in uncalibrated mode
CalibrationMode currentMode = UNCALIBRATED;


// ============================================
// Hardware control
// ============================================

int jointToPulse(float command) {

    return round(
        PULSE_ZERO +
        command * PULSE_PER_DEGREE
    );
}


bool moveToTarget(float target) {

    float command;

    if (!calibrate(target, currentMode, command)) {
        Serial.println("ERROR: Invalid target");
        return false;
    }

    int pulse = jointToPulse(command);

    if (pulse < SAFE_PULSE_MIN ||
        pulse > SAFE_PULSE_MAX) {

        Serial.println("ERROR: Unsafe pulse width");
        return false;
    }

    joint1.writeMicroseconds(pulse);

    Serial.print("Mode: M");
    Serial.print((int)currentMode);

    Serial.print(" | Target: ");
    Serial.print(target, 2);

    Serial.print(" deg | Command: ");
    Serial.print(command, 2);

    Serial.print(" deg | Pulse: ");
    Serial.print(pulse);
    Serial.println(" us");

    return true;
}


// ============================================
// User interface
// ============================================

void printMenu() {

    Serial.println();
    Serial.println("=== MicroArm 01 ===");
    Serial.println("Experiment 002");
    Serial.println("Servo Compensation");
    Serial.println();
    Serial.println("M0 : Uncalibrated");
    Serial.println("M1 : Linear calibration");
    Serial.println("M2 : Piecewise calibration");
    Serial.println("H  : Mechanical reference");
    Serial.println("?  : Show menu");
    Serial.println();
    Serial.println("Enter target angle:");
    Serial.println("-60.0 to +60.0 degrees");
    Serial.println();
    Serial.println("T  : Start validation experiment");
    Serial.println("X  : Abort validation experiment");
    Serial.println("S  : Skip current measurement");
    Serial.println("Y  : Start automatic timing test");
    Serial.println("A  : Automatic video validation");
}


void setup() {

    Serial.begin(115200);

    joint1.setPeriodHertz(PWM_FREQUENCY);

    joint1.attach(
        SERVO_PIN,
        PULSE_MIN,
        PULSE_MAX
    );

    joint1.writeMicroseconds(PULSE_ZERO);

    printMenu();
}


void loop() {

    updateValidation();
    updateTimingTest();

    if (!Serial.available()) {
        return;
    }

    String input = Serial.readStringUntil('\n');

    input.trim();
    input.toUpperCase();

    if (input.length() == 0) {
        return;
    }

    // Route input to validation module
    if (validationActive()) {

        handleValidationInput(input);
        return;
    }

    if (timingTestActive()) {

        handleTimingTestInput(input);
        return;
    }

    // Start validation experiment
    if (input == "T") {

        startValidation();
        return;
    }

    if (input == "A") {

        startValidation(true);
        return;
    }

    if (input == "Y") {

        startTimingTest();
        return;
    }

    if (input == "M0") {

        currentMode = UNCALIBRATED;
        Serial.println("Mode M0 selected");

    } else if (input == "M1") {

        currentMode = LINEAR;
        Serial.println("Mode M1 selected");

    } else if (input == "M2") {

        currentMode = PIECEWISE;
        Serial.println("Mode M2 selected");

    } else if (input == "H") {

        joint1.writeMicroseconds(PULSE_ZERO);
        Serial.println("Reference: 1500 us");

    } else if (input == "?") {

        printMenu();

    } else {

        char* end;

        float target = strtof(
            input.c_str(),
            &end
        );

        if (end != input.c_str() && *end == '\0') {
            moveToTarget(target);
        } else {
            Serial.println("Invalid command");
        }
    }
}