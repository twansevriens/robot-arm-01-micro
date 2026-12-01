# Experiment 001 – SG90 Servo Characterisation

**Project:** MicroArm 01  
**Date:** 2026-11-30  
**Status:** Preliminary investigation

## Accompanying article

The experimental setup, calibration jig, measurement
methodology and interpretation of the results are
documented in:

[Characterising an SG90 Micro Servo](https://twan.sevriens.com/engineering/characterising-sg90-micro-servo.html)

## 1. Objective

Before developing the mechanical structure and control software of the robot arm, the positioning characteristics of the selected servo motor need to be understood.

This experiment investigates:

- Usable angular range
- Relationship between commanded and physical angles
- Linearity of the angular response
- Direction-dependent positioning behaviour (hysteresis)
- Effective positioning resolution
- Return-to-position behaviour

The results will inform the mechanical design, joint calibration and motion control of the robot arm.

## 2. Experimental setup

A custom 3D-printed servo calibration station was designed in OpenSCAD to measure the physical angular displacement of the servo.

### Hardware

| Component | Specification |
|---|---|
| Servo | Tower Pro SG90, 9 g |
| Microcontroller | ESP32-WROOM-32 |
| Power supply | PeakTech P 6225 A |
| Servo supply voltage | 5 V |
| Control signal | GPIO 18 |
| PWM frequency | 50 Hz |
| Minimum configured pulse width | 800 µs |
| Maximum configured pulse width | 2200 µs |
| Calibration scale diameter | 140 mm |
| Measurement pointer radius | 65 mm |
| Scale graduation | 1° |

The servo is powered by an external laboratory power supply. The ESP32 is powered through USB, with a common ground between the microcontroller and the servo power supply.

The experiment is performed without an external mechanical load other than the measurement pointer.

### Mechanical design

The calibration station consists of:

- Servo mounting bracket
- Base plate
- Elevated circular measurement platform
- Printed angular scale
- Servo-mounted measurement pointer

The OpenSCAD source files are available in the [hardware directory](../../hardware/servo-calibration/).

### Firmware

The servo is controlled using the Arduino framework and the ESP32Servo library.

The [ESP32 firmware](../../firmware/esp32/) provides manual positioning and automated experiment sequences.

The initial measurements were collected using manual positioning commands. Automated sequences were subsequently implemented to support repeatable demonstrations and video recording.

## 3. Methodology

### 3.1 Operating limits

Initial testing revealed audible buzzing near the upper command limit of 180°.

To avoid operating near the mechanical limits of the servo, the command range was restricted to 10–170° for subsequent experiments.

These limits are provisional and specific to the tested servo and PWM configuration.

### 3.2 Reference position

A command of 90° corresponds nominally to a pulse width of 1500 µs.

The initial physical angle measured at this command was 60.5°.

The absolute angular offset depends on the mounting orientation of the servo horn and measurement pointer. Therefore, the difference between commanded and measured absolute angles should not be interpreted directly as servo positioning error.

### 3.3 Angular sweep

The servo was moved through its selected operating range in increments of 10°.

Measurements were collected in both increasing and decreasing directions to investigate the angular response and direction-dependent positioning behaviour.

Physical angles were read visually from the measurement scale.

### 3.4 Small-step response

A second experiment investigated the response to small changes in the commanded angle.

The servo was commanded from 90° to 100° in increments of 1° and subsequently returned to 90° using the same step size.

Each command increment corresponds nominally to a pulse width change of approximately 7.78 µs.

The physical position and observable movements were recorded.

## 4. Measurement data

The experimental measurements are available as CSV files:

- [Angular sweep](angular_sweep.csv)
- [Small-step resolution test](resolution_test.csv)

All angular values are expressed in degrees.

Empty cells indicate missing measurements. Some intermediate positions were inferred from the absence of reported movement and are identified in the notes column.

For numerical analysis, the measured angle of 353.5° was unwrapped to −6.5°.

## 5. Preliminary results

### 5.1 Angular range

| Parameter | Value |
|---|---:|
| Minimum commanded angle | 10° |
| Maximum commanded angle | 170° |
| Commanded angular range | 160° |
| Minimum measured angle | −6.5° |
| Maximum measured angle | 122.5° |
| Observed physical angular range | 129° |
| Average movement ratio | 80.6% |

The observed physical angular displacement was smaller than the nominal commanded displacement.

The measurements also suggest that the relationship between commanded and physical angles is not perfectly linear.

### 5.2 Hysteresis

The measured physical position differed depending on the direction from which the target position was approached.

During the angular sweep, the observed direction-dependent differences ranged from approximately 0° to 1°.

Possible contributing factors include:

- Mechanical backlash in the servo gearbox
- Internal controller deadband
- Static friction
- Mechanical play in the calibration station
- Visual measurement uncertainty

Further experiments are required to distinguish between these effects.

### 5.3 Positioning resolution

The servo did not consistently respond to individual 1° command increments.

During the increasing small-step experiment, observable movements occurred in steps of approximately 1.5–2.5°, with several commands producing no visible movement.

The typical observed movement step was approximately 2°.

This demonstrates that the resolution of the software command does not necessarily correspond to the effective physical positioning resolution of the actuator.

### 5.4 Return-to-position behaviour

The initial physical reference angle was 60.5°.

After completing the angular sweep, the measured reference angle