# System Design – Sensor Fusion

## Project Overview

A sensor-fusion system that combines readings from three noisy sensors into one estimate of an object's position, and compares the sensor readings and fusion methods using RMSE.

## Project Leader

Lena

## Task Table

| ID | Task Name | Menu | Member | Files / Functions | Expected Deliverable | Status |
|----|-----------|------|--------|-------------------|----------------------|--------|
| T1 | Trajectory generation | 1 | Afraa | trajectory.h/.cpp – generateTrajectory() | Object's true trajectory (time, position) | Implemented |
| T2 | Sensors simulation | 2 | Afraa | sensors.h/.cpp – simulateSensors() | Noisy readings from 3 sensors, with optional dropouts | Implemented |
| T3 | Weighted-average fusion | 3 | Lena | fusion.h/.cpp – weightedAverage() | One fused estimate per time step | Implemented |
| T4 | Kalman filter | 4 | Lena | kalman.h/.cpp – kalmanFilter() | Kalman-filtered estimate per time step | Implemented |
| T5 | Calculate RMSE | 5 | Afraa | analysis.h/.cpp – calculateRMSE() | RMSE for each sensor and each fusion method | Implemented |
| T6 | Display results | 6 | Lena | display.h/.cpp – displayResults() | Readable table of readings, estimates, and RMSE | Implemented |
| T7 | Noise and dropout experiments | 7 | Afraa | experiments.h/.cpp – runExperiments() | Effect of noise/dropouts on RMSE | Implemented |
| T8 | Testing and integration | 8 | Team | tests.h/.cpp – runTests() | Tests of individual tasks and integrated program | Implemented |

## System Design

### Class Design

**Reading** (struct, state.h)
- Data: `value` (measured position), `valid` (false = sensor dropout).

**SystemState** (state.h)
- Data: `time`, `truth`, `readings[3]` (vector of Reading), `noiseStd[3]`, `dropoutProb[3]`, `weightedEstimate`, `kalmanEstimate`, `rmseSensor[3]`, `rmseWeighted`, `rmseKalman`, `rmseComputed`.
- Methods: `hasTrajectory()`, `hasSensorData()`.

The fields are public so tasks can share them. Each task reads the output of earlier tasks and writes its own results.

### Menu Design

1. Generate Trajectory
2. Simulate Sensors
3. Weighted-Average Sensor Fusion
4. Kalman Filter
5. Calculate RMSE
6. Display Results
7. Run Noise and Dropout Experiments
8. Test and Integrate System
9. Exit

### File Structure

```
main.cpp                 menu + switch
state.h                  SystemState, Reading
trajectory.h/.cpp        T1
sensors.h/.cpp           T2
fusion.h/.cpp            T3
kalman.h/.cpp            T4
analysis.h/.cpp           T5
display.h/.cpp            T6
experiments.h/.cpp        T7
tests.h/.cpp              T8
README.md                build and run instructions
design.md                system design
```

### Implementation Details

- T1 creates 50 samples with a 0.2-second time step. The true position follows a smooth sinusoidal trajectory.
- T2 simulates three sensors. Their default noise standard deviations are 0.5, 1.0, and 2.0. Readings can be marked invalid based on each sensor's dropout probability.
- T3 combines valid readings using inverse variance weights, so sensors with lower noise have more influence.
- T4 applies a one-dimensional Kalman filter. At each time step it predicts the estimate uncertainty, then updates the estimate using each valid sensor measurement.
- T5 calculates root mean square error between the known true position and each available sensor/fusion estimate.
- T6 displays up to the first 10 samples and the RMSE values when they have been calculated.
- T7 compares low, medium, and high noise/dropout settings, then restores the original sensor settings and recalculates the baseline.
- T8 checks trajectory size, sensor output sizes, exact weighted estimates for zero-noise readings, Kalman output size, RMSE, and the integrated pipeline.

### Data Flow

T1 writes `time` and `truth` -> T2 reads `truth` and writes `readings` -> T3/T4 read `readings` and write estimates -> T5 reads the truth and estimates and writes RMSE -> T6 displays the results. T7 re-runs the pipeline with changed noise/dropout settings. T8 runs integration checks.

## Member Contributions

The task ownership is listed in the task table. Add a brief description of each member's actual work and review/testing contributions before submitting the report.
