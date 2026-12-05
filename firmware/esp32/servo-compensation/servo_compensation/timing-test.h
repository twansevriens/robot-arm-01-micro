
#ifndef TIMING_TEST_H
#define TIMING_TEST_H

#include <Arduino.h>
#include "calibration.h"

extern CalibrationMode currentMode;

bool moveToTarget(float target);
int jointToPulse(float command);

// ============================================
// Timing test configuration
// ============================================

struct TimingStep {
    const char* phase;
    float target;
    unsigned long duration;
};

const TimingStep TIMING_SEQUENCE[] = {

    // Preparation
    {"PREPARE",    0.0f, 3000},

    // Start synchronisation
    {"SYNC_START", -50.0f, 1000},
    {"SYNC_START",  50.0f, 1000},
    {"SYNC_START", -50.0f, 1000},
    {"SYNC_START",  50.0f, 1000},
    {"SYNC_START",   0.0f, 2000},

    // Prepositioning
    {"PREPOSITION", -60.0f, 1500},

    // Measurement sequence
    {"MEASURE", -55.0f, 5000},
    {"MEASURE", -35.0f, 5000},
    {"MEASURE", -15.0f, 5000},
    {"MEASURE",  15.0f, 5000},
    {"MEASURE",  35.0f, 5000},
    {"MEASURE",  55.0f, 5000},

    // End synchronisation
    {"SYNC_END",   0.0f, 1000},
    {"SYNC_END", -50.0f, 1000},
    {"SYNC_END",  50.0f, 1000},
    {"SYNC_END", -50.0f, 1000},
    {"SYNC_END",  50.0f, 1000},
    {"SYNC_END",   0.0f, 2000}
};

const int TIMING_STEPS =
    sizeof(TIMING_SEQUENCE) /
    sizeof(TIMING_SEQUENCE[0]);

// ============================================
// Timing test state
// ============================================

bool timingRunning = false;

int timingIndex = 0;
int timingMeasurement = 0;

unsigned long timingStart = 0;
unsigned long timingStepStart = 0;

CalibrationMode timingPreviousMode =
    UNCALIBRATED;


bool timingTestActive() {
    return timingRunning;
}


// ============================================
// Stop timing test
// ============================================

void stopTimingTest(bool completed) {

    timingRunning = false;
    currentMode = timingPreviousMode;

    Serial.println();

    if (completed) {
        Serial.println("=== Timing test completed ===");
    } else {
        Serial.println("=== Timing test aborted ===");
    }

    Serial.print("Elapsed time (ms): ");
    Serial.println(millis() - timingStart);

    Serial.print("Measurement positions: ");
    Serial.println(timingMeasurement);

    Serial.println("Manual control restored.");
}


// ============================================
// Execute current step
// ============================================

void executeTimingStep() {

    const TimingStep &step =
        TIMING_SEQUENCE[timingIndex];

    float command;

    if (!calibrate(step.target, currentMode, command)) {
        stopTimingTest(false);
        return;
    }

    int pulse = jointToPulse(command);

    timingStepStart = millis();

    unsigned long elapsed =
        timingStepStart - timingStart;

    if (!moveToTarget(step.target)) {
        stopTimingTest(false);
        return;
    }

    bool measurement =
        strcmp(step.phase, "MEASURE") == 0;

    if (measurement) {
        timingMeasurement++;
    }

    // Machine-readable timing output
    Serial.print("TIMING,");
    Serial.print(timingIndex + 1);
    Serial.print(",");
    Serial.print(step.phase);
    Serial.print(",");
    Serial.print(measurement ? timingMeasurement : 0);
    Serial.print(",");
    Serial.print(elapsed);
    Serial.print(",");
    Serial.print(step.target, 2);
    Serial.print(",");
    Serial.print(command, 4);
    Serial.print(",");
    Serial.print(pulse);
    Serial.print(",");
    Serial.print(step.duration);
    Serial.print(",");

    // Recommended video frame timestamp
    if (measurement) {
        Serial.println(elapsed + 3000);
    } else {
        Serial.println();
    }
}


// ============================================
// Start timing test
// ============================================

void startTimingTest() {

    if (timingRunning) {
        return;
    }

    timingPreviousMode = currentMode;
    currentMode = UNCALIBRATED;

    timingIndex = 0;
    timingMeasurement = 0;
    timingRunning = true;

    Serial.println();
    Serial.println("=== Timing test started ===");

    Serial.println(
        "TIMING,step,phase,measurement,"
        "elapsed_ms,target_deg,command_deg,"
        "pulse_us,duration_ms,sample_ms"
    );

    timingStart = millis();

    executeTimingStep();
}


// ============================================
// Non-blocking timing update
// ============================================

void updateTimingTest() {

    if (!timingRunning) {
        return;
    }

    unsigned long elapsed =
        millis() - timingStepStart;

    if (elapsed >= TIMING_SEQUENCE[timingIndex].duration) {

        timingIndex++;

        if (timingIndex >= TIMING_STEPS) {
            stopTimingTest(true);
            return;
        }

        executeTimingStep();
    }
}


// ============================================
// Handle input during timing test
// ============================================

void handleTimingTestInput(String input) {

    if (input == "X") {
        stopTimingTest(false);
    } else {
        Serial.println("Timing test running. X = Abort");
    }
}

#endif
