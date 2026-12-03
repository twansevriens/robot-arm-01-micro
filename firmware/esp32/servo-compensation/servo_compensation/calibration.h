#ifndef CALIBRATION_H
#define CALIBRATION_H

// ============================================
// MicroArm 01
// Experiment 002 - SG90 Servo Calibration
// Data derived from experiment 001
// ============================================

// Linear calibration coefficients
const float CAL_GAIN = 0.81176471f;
const float CAL_OFFSET = -0.77941176f;

// Piecewise calibration lookup table
const int CAL_POINTS = 17;

const float CAL_MEASURED[CAL_POINTS] = {
    -67.00f, -58.75f, -50.00f, -41.00f,
    -33.00f, -24.75f, -16.25f, -8.00f,
      0.00f,   8.00f,  15.75f, 24.00f,
     32.25f,  40.00f,  48.00f, 55.50f,
     62.00f
};

const float CAL_COMMANDED[CAL_POINTS] = {
    -80.00f, -70.00f, -60.00f, -50.00f,
    -40.00f, -30.00f, -20.00f, -10.00f,
      0.00f,  10.00f,  20.00f,  30.00f,
     40.00f,  50.00f,  60.00f,  70.00f,
     80.00f
};

// Available calibration methods
enum CalibrationMode {
    UNCALIBRATED = 0,
    LINEAR = 1,
    PIECEWISE = 2
};

// Common experimental target limits
const float TARGET_MIN = -60.0f;
const float TARGET_MAX =  60.0f;

// Previously tested relative command limits
const float COMMAND_MIN = -80.0f;
const float COMMAND_MAX =  80.0f;


// M0 - No calibration
inline float uncalibrated(float target) {
    return target;
}


// M1 - Inverse linear calibration
inline float linearCalibration(float target) {
    return (target - CAL_OFFSET) / CAL_GAIN;
}


// M2 - Inverse piecewise interpolation
inline float piecewiseCalibration(float target) {

    for (int i = 0; i < CAL_POINTS - 1; i++) {

        float y1 = CAL_MEASURED[i];
        float y2 = CAL_MEASURED[i + 1];

        if (target >= y1 && target <= y2) {

            float x1 = CAL_COMMANDED[i];
            float x2 = CAL_COMMANDED[i + 1];

            return x1 +
                (target - y1) /
                (y2 - y1) *
                (x2 - x1);
        }
    }

    // Invalid target: caller must reject it
    return 1000.0f;
}


// Select and apply calibration method
inline bool calibrate(
    float target,
    CalibrationMode mode,
    float &command
) {
    if (!(target >= TARGET_MIN &&
          target <= TARGET_MAX)) {
        return false;
    }

    switch (mode) {

        case UNCALIBRATED:
            command = uncalibrated(target);
            break;

        case LINEAR:
            command = linearCalibration(target);
            break;

        case PIECEWISE:
            command = piecewiseCalibration(target);
            break;

        default:
            return false;
    }

    return command >= COMMAND_MIN &&
           command <= COMMAND_MAX;
}

#endif