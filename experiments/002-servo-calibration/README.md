# Experiment 002 – Servo Calibration

## Objective

Investigate whether software-based calibration can improve the positioning accuracy of a low-cost SG90 micro servo.

This experiment builds on Experiment 001 (Servo Characterization), in which the relationship between commanded and measured servo angles was investigated.

## Calibration Methods

Three different positioning methods are implemented and compared:

- **M0 – Uncalibrated:** Direct conversion of the target angle into a PWM pulse width.
- **M1 – Linear calibration:** Compensation for systematic gain and offset errors using linear regression.
- **M2 – Piecewise linear calibration:** Compensation using interpolation between 17 experimentally determined calibration points.

The linear calibration model was derived from the measurements obtained in Experiment 001:

```
measured_angle = 0.81176471 × commanded_angle - 0.77941176
```

The inverse of this relationship is used to calculate the compensated command angle.

## Hardware

- SG90 micro servo
- ESP32 microcontroller
- External 5 V power supply
- 3D-printed servo calibration station
- Angular measurement scale
- Smartphone camera mounted above the calibration station

## Experimental Procedure

The ESP32 firmware automatically executes a sequence of servo movements for each calibration method.

The validation experiment consists of:

- 3 calibration methods
- 2 repetitions
- 2 movement directions
- 6 target angles: −55°, −35°, −15°, +15°, +35°, +55°
- 72 measurements in total

Each target position is held for 2.5 seconds, with the optical measurement scheduled 2 seconds after the movement command.

The experiment is recorded on video. Four initial synchronization movements allow the video recording to be aligned with the timestamped firmware log.

## Optical Angle Measurement

A Python-based image processing pipeline is used to determine the actual servo position from the video recording.

The processing steps include:

1. Parsing the firmware serial log.
2. Synchronizing firmware timestamps with the video timeline.
3. Extracting individual video frames.
4. Applying perspective correction.
5. Detecting the yellow servo pointer using HSV color segmentation.
6. Estimating the pointer orientation using line fitting.
7. Calculating the measured joint angle and positioning error.
8. Comparing the three calibration methods.

The positioning error is defined as:

```
positioning_error = measured_joint_angle - target_angle
```

## Results

| Calibration method | Measurements | MAE | RMSE | Maximum absolute error | MAE reduction |
|---|---:|---:|---:|---:|---:|
| M0 – Uncalibrated | 24 | 6.329° | 6.993° | 11.251° | — |
| M1 – Linear | 24 | 0.995° | 1.178° | 2.285° | 84.28% |
| M2 – Piecewise linear | 24 | 0.769° | 0.886° | 1.511° | 87.85% |

![Servo positioning error by calibration mode](positioning-error.png)

Both calibration methods substantially reduce the measured positioning error.

Linear calibration compensates for most of the systematic error, while piecewise linear calibration provides an additional improvement by accounting for nonlinear behavior.

Compared with the uncalibrated baseline, piecewise linear calibration reduces the mean absolute positioning error by approximately 88%.

## Limitations

- Only one SG90 servo was investigated.
- Measurements were performed without an external mechanical load.
- Only six target angles and two repetitions per movement direction were evaluated.
- The absolute uncertainty of the optical measurement system has not been quantified.
- Calibration compensates for systematic positioning errors but does not inherently improve the mechanical resolution, backlash, or repeatability of the servo.

The results should therefore not be generalized to all SG90 servos.

## Repository Contents

| File | Description |
|---|---|
| `servo_calibration.ipynb` | Derivation of the calibration models |
| `video-angle-detection.ipynb` | Video-based angle measurement and validation analysis |
| `validation-serial.txt` | Original firmware serial log |
| `validation-results.csv` | Individual measurement results |
| `validation-summary.csv` | Statistical comparison of calibration methods |
| `positioning-error.png` | Visualization of positioning errors |

## Reproducing the Analysis

The Python analysis uses Jupyter Notebook and the following libraries:

- NumPy
- pandas
- Matplotlib
- OpenCV

Install the dependencies using:

```bash
pip install jupyter numpy pandas matplotlib opencv-python
```

Configure the local video and firmware log paths in the video analysis notebook before executing it.

The original video recording is not included in the repository due to its file size. The exported measurement dataset and statistical summary are provided to allow independent analysis of the experimental results without the video.

Reproducing the optical angle measurements requires the original recording or a new recording with appropriate synchronization and perspective calibration.

## Conclusion

This experiment demonstrates that software-based calibration can significantly improve the positioning accuracy of an inexpensive servo motor under the tested conditions, without modifying its hardware.

It also establishes an automated experimental workflow combining embedded firmware, video-based measurement, and statistical analysis that can be reused in future MicroArm 01 experiments.