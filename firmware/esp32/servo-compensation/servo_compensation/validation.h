#ifndef VALIDATION_H
#define VALIDATION_H

#include <Arduino.h>
#include "calibration.h"

// ============================================
// Experiment configuration
// ============================================


const int VALIDATION_MODES = 3;
const int VALIDATION_REPETITIONS = 2;

const float VALIDATION_TARGET_ANGLES[] = {
    -55.0f,
    -35.0f,
    -15.0f,
     15.0f,
     35.0f,
     55.0f
};

const int VALIDATION_TARGETS =
    sizeof(VALIDATION_TARGET_ANGLES) /
    sizeof(VALIDATION_TARGET_ANGLES[0]);

const float VALIDATION_PREPOSITION_MIN = -60.0f;
const float VALIDATION_PREPOSITION_MAX = 60.0f;

const float REFERENCE_SCALE_ANGLE = 60.5f;

const unsigned long SETTLING_TIME_MS = 1500;

const int VALIDATION_TOTAL =
    VALIDATION_MODES *
    VALIDATION_REPETITIONS *
    VALIDATION_TARGETS * 2;

const unsigned long AUTO_HOLD_MS = 2500;
const unsigned long AUTO_SAMPLE_MS = 2000;

bool automaticValidation = false;

unsigned long experimentStart = 0;
unsigned long movementTimestamp = 0;
// ============================================
// External hardware functions
// ============================================

extern CalibrationMode currentMode;

bool moveToTarget(float target);
int jointToPulse(float command);


// ============================================
// Validation state machine
// ============================================

enum ValidationState {
    VALIDATION_IDLE,
    VALIDATION_PREPARING,
    VALIDATION_SYNC,
    VALIDATION_PREPOSITIONING,
    VALIDATION_SETTLING,
    VALIDATION_AWAITING_MEASUREMENT,
    VALIDATION_AUTO_HOLD
};

int syncStep = 0;

const float SYNC_TARGETS[] = {
    -50.0f,
     50.0f,
    -50.0f,
     50.0f
};

const int SYNC_STEPS = 4;

const unsigned long PREPARE_TIME_MS = 3000;
const unsigned long SYNC_HOLD_MS = 1000;

ValidationState validationState = VALIDATION_IDLE;

int validationMode = 0;
int validationRepetition = 0;
int validationDirection = 0;
int validationTargetIndex = 0;

int validationMeasurement = 0;
int validationSkipped = 0;

float validationTarget = 0.0f;

unsigned long validationTimestamp = 0;

CalibrationMode previousMode = UNCALIBRATED;


// ============================================
// State information
// ============================================

bool validationActive() {
    return validationState != VALIDATION_IDLE;
}


const char* validationDirectionName() {

    if (validationDirection == 0) {
        return "increasing";
    }

    return "decreasing";
}

float getValidationTarget() {

    if (validationDirection == 0) {
        return VALIDATION_TARGET_ANGLES[
            validationTargetIndex
        ];
    }

    return VALIDATION_TARGET_ANGLES[
        VALIDATION_TARGETS - 1 -
        validationTargetIndex
    ];
}


// ============================================
// Stop validation
// ============================================

void stopValidation(bool completed) {

    validationState = VALIDATION_IDLE;
    currentMode = previousMode;

    Serial.println();

    if (completed) {
        Serial.println("=== Validation completed ===");
    } else {
        Serial.println("=== Validation aborted ===");
    }

    Serial.print("Processed: ");
    Serial.println(validationMeasurement);

    Serial.print("Recorded: ");
    Serial.println(
        validationMeasurement - validationSkipped
    );

    Serial.print("Skipped: ");
    Serial.println(validationSkipped);

    Serial.println("Servo remains at current position.");
    Serial.println("Manual control restored.");
}


// ============================================
// Prepare sweep
// ============================================

void prepareValidationSweep() {

    currentMode = (CalibrationMode) validationMode;

    float preposition;

    if (validationDirection == 0) {
        preposition = VALIDATION_PREPOSITION_MIN;
    } else {
        preposition = VALIDATION_PREPOSITION_MAX;
    }

    Serial.println();
    Serial.println("=== New sweep ===");

    Serial.print("Mode: M");
    Serial.println(validationMode);

    Serial.print("Repetition: ");
    Serial.print(validationRepetition + 1);
    Serial.print("/");
    Serial.println(VALIDATION_REPETITIONS);

    Serial.print("Direction: ");
    Serial.println(validationDirectionName());

    Serial.print("Prepositioning: ");
    Serial.println(preposition, 2);

    if (!moveToTarget(preposition)) {
        stopValidation(false);
        return;
    }

    validationTimestamp = millis();
    validationState = VALIDATION_PREPOSITIONING;
}


// ============================================
// Move to measurement target
// ============================================

void moveToValidationTarget() {

    validationTarget = getValidationTarget();

    Serial.println();

    Serial.print("Measurement: ");
    Serial.print(validationMeasurement + 1);
    Serial.print("/");
    Serial.println(VALIDATION_TOTAL);

    if (!moveToTarget(validationTarget)) {
        stopValidation(false);
        return;
    }

    validationTimestamp = millis();
    movementTimestamp = validationTimestamp;

    if (automaticValidation) {
        validationState = VALIDATION_AUTO_HOLD;
    } else {
        validationState = VALIDATION_SETTLING;
    }
}


// ============================================
// Start validation
// ============================================

void startValidation(bool automatic = false) {

    if (validationActive()) {
        Serial.println("Validation already running.");
        return;
    }

    previousMode = currentMode;

    validationMode = 0;
    validationRepetition = 0;
    validationDirection = 0;
    validationTargetIndex = 0;

    validationMeasurement = 0;
    validationSkipped = 0;

    automaticValidation = automatic;
    experimentStart = millis();
    syncStep = 0;

    Serial.println();
    Serial.println("=== Servo calibration validation ===");

    Serial.print("Total measurements: ");
    Serial.println(VALIDATION_TOTAL);

    Serial.println("Enter measured scale angle.");
    Serial.println("S = Skip measurement");
    Serial.println("X = Abort validation");

    Serial.println();

    if (automaticValidation) {

        Serial.println("Automatic validation selected.");

        Serial.println(
            "AUTO,measurement,mode,repetition,"
            "direction,target_deg,command_deg,"
            "pulse_us,move_ms,sample_ms"
        );

        Serial.println("Preparing synchronisation...");

        currentMode = UNCALIBRATED;

        validationTimestamp = millis();
        validationState = VALIDATION_PREPARING;

    } else {

        Serial.println(
            "CSV,mode,repetition,direction,"
            "target_deg,command_deg,pulse_us,"
            "measured_scale_deg"
        );

        prepareValidationSweep();
    }
}


// ============================================
// Advance experiment
// ============================================

void advanceValidation() {

    validationMeasurement++;
    validationTargetIndex++;

    // More targets in current sweep
    if (validationTargetIndex < VALIDATION_TARGETS) {

        moveToValidationTarget();
        return;
    }

    validationTargetIndex = 0;
    validationDirection++;

    // Switch from increasing to decreasing
    if (validationDirection < 2) {

        prepareValidationSweep();
        return;
    }

    validationDirection = 0;
    validationRepetition++;

    // Start next repetition
    if (validationRepetition < VALIDATION_REPETITIONS) {

        prepareValidationSweep();
        return;
    }

    validationRepetition = 0;
    validationMode++;

    // Start next calibration method
    if (validationMode < VALIDATION_MODES) {

        prepareValidationSweep();
        return;
    }

    // All measurements completed
    stopValidation(true);
}

void recordAutomaticMeasurement() {

    float command;

    if (!calibrate(
        validationTarget,
        currentMode,
        command
    )) {
        stopValidation(false);
        return;
    }

    int pulse = jointToPulse(command);

    unsigned long moveTime =
        movementTimestamp - experimentStart;

    unsigned long sampleTime =
        moveTime + AUTO_SAMPLE_MS;

    Serial.print("AUTO,");
    Serial.print(validationMeasurement + 1);
    Serial.print(",M");
    Serial.print(validationMode);
    Serial.print(",");
    Serial.print(validationRepetition + 1);
    Serial.print(",");
    Serial.print(validationDirectionName());
    Serial.print(",");
    Serial.print(validationTarget, 2);
    Serial.print(",");
    Serial.print(command, 4);
    Serial.print(",");
    Serial.print(pulse);
    Serial.print(",");
    Serial.print(moveTime);
    Serial.print(",");
    Serial.println(sampleTime);

    advanceValidation();
}

// ============================================
// Record measurement
// ============================================

void recordValidationMeasurement(
    float measuredScale,
    bool skipped = false
) {

    float command;

    if (!calibrate(
        validationTarget,
        currentMode,
        command
    )) {
        stopValidation(false);
        return;
    }

    int pulse = jointToPulse(command);

    // Machine-readable CSV output
    Serial.print("CSV,M");
    Serial.print(validationMode);
    Serial.print(",");

    Serial.print(validationRepetition + 1);
    Serial.print(",");

    Serial.print(validationDirectionName());
    Serial.print(",");

    Serial.print(validationTarget, 2);
    Serial.print(",");

    Serial.print(command, 4);
    Serial.print(",");

    Serial.print(pulse);
    Serial.print(",");

    if (skipped) {

        // Leave measurement field empty
        Serial.println();
        validationSkipped++;

        Serial.println("Measurement skipped.");

    } else {

        Serial.println(measuredScale, 2);

        // Handle circular scale wraparound
        float measuredJoint =
            measuredScale - REFERENCE_SCALE_ANGLE;

        if (measuredJoint > 180.0f) {
            measuredJoint -= 360.0f;
        }

        if (measuredJoint < -180.0f) {
            measuredJoint += 360.0f;
        }

        float error =
            measuredJoint - validationTarget;

        Serial.print("Measured joint: ");
        Serial.println(measuredJoint, 2);

        Serial.print("Positioning error: ");
        Serial.println(error, 2);

        Serial.println("Measurement recorded.");
    }

    advanceValidation();
}


// ============================================
// Process user input during validation
// ============================================

void handleValidationInput(String input) {

    if (input == "X") {

        stopValidation(false);
        return;
    }

    if (validationState !=
        VALIDATION_AWAITING_MEASUREMENT) {

        Serial.println("Please wait for servo to settle.");
        return;
    }

    if (input == "S") {

        recordValidationMeasurement(0.0f, true);
        return;
    }

    char* end;

    float measuredScale = strtof(
        input.c_str(),
        &end
    );

    if (end == input.c_str() ||
        *end != '\0' ||
        !isfinite(measuredScale)) {

        Serial.println("Invalid measurement.");
        return;
    }

    if (measuredScale < 0.0f ||
        measuredScale >= 360.0f) {

        Serial.println("Enter scale angle from 0 to below 360.");
        return;
    }

    recordValidationMeasurement(measuredScale);
}

void moveToSyncTarget() {

    float target = SYNC_TARGETS[syncStep];

    if (!moveToTarget(target)) {
        stopValidation(false);
        return;
    }

    validationTimestamp = millis();

    Serial.print("SYNC,");
    Serial.print(syncStep + 1);
    Serial.print(",");
    Serial.print(target, 2);
    Serial.print(",");
    Serial.println(
        validationTimestamp - experimentStart
    );

    validationState = VALIDATION_SYNC;
}
// ============================================
// Non-blocking state machine update
// ============================================

void updateValidation() {

    if (!validationActive()) {
        return;
    }

    unsigned long elapsed =
        millis() - validationTimestamp;

    switch (validationState) {

        case VALIDATION_PREPOSITIONING:

            if (elapsed >= SETTLING_TIME_MS) {

                moveToValidationTarget();
            }

            break;

        case VALIDATION_SETTLING:

            if (elapsed >= SETTLING_TIME_MS) {

                Serial.print("Desired scale: ");

                float desiredScale =
                    REFERENCE_SCALE_ANGLE +
                    validationTarget;

                Serial.println(desiredScale, 2);

                Serial.println(
                    "Enter measured scale angle:"
                );

                validationState =
                    VALIDATION_AWAITING_MEASUREMENT;
            }

            break;

        case VALIDATION_AWAITING_MEASUREMENT:
        case VALIDATION_IDLE:
            break;
        case VALIDATION_PREPARING:

            if (elapsed >= PREPARE_TIME_MS) {

                moveToSyncTarget();
            }

            break;

        case VALIDATION_SYNC:

            if (elapsed >= SYNC_HOLD_MS) {

                syncStep++;

                if (syncStep < SYNC_STEPS) {

                    moveToSyncTarget();

                } else {

                    prepareValidationSweep();
                }
            }

            break;


        case VALIDATION_AUTO_HOLD:

            if (elapsed >= AUTO_HOLD_MS) {

                recordAutomaticMeasurement();
            }

            break;
            }
    }

#endif