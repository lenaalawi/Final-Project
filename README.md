# Sensor Fusion System

A C++17 program that combines readings from three simulated sensors into a single position estimate. It uses weighted-average sensor fusion and a one-dimensional Kalman filter, then evaluates sensor and fusion accuracy using root mean square error (RMSE).

**Team:** Afraa and Lena  
**Project Leader (Iteration 4):** Lena

## Requirements

- A C++17-compatible compiler, such as `g++`
- `make` (optional; the project can also be compiled directly)

## Build

Using the Makefile:

```bash
make
```

Or compile directly:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp trajectory.cpp sensors.cpp fusion.cpp kalman.cpp analysis.cpp display.cpp experiments.cpp tests.cpp -o sensor_fusion
```

## Run

After building, start the program with:

```bash
./sensor_fusion
```

The program displays a menu and accepts options 1–9. Non-numeric input and menu choices outside this range are handled with an error message.

## Menu Options

| Option | Task | Owner |
|---|---|---|
| 1 | Generate Trajectory | Afraa |
| 2 | Simulate Sensors | Afraa |
| 3 | Weighted-Average Sensor Fusion | Lena |
| 4 | Kalman Filter | Lena |
| 5 | Calculate RMSE | Afraa |
| 6 | Display Results | Lena |
| 7 | Run Noise and Dropout Experiments | Afraa |
| 8 | Test and Integrate System | Team |
| 9 | Exit | — |

### Recommended order

1. Select **1** to generate the trajectory.
2. Select **2** to simulate readings from the three sensors.
3. Select **3** to calculate weighted-average estimates.
4. Select **4** to calculate Kalman-filter estimates.
5. Select **5** to calculate RMSE.
6. Select **6** to display the readings, estimates, and RMSE results.
7. Select **7** to run the noise and dropout experiments.
8. Select **8** to run the integration and edge-case tests.
9. Select **9** to exit.

Options that require earlier data display a message if the required trajectory or sensor readings have not yet been generated.

## System Behavior

- The trajectory contains **50 samples**, spaced **0.2 seconds** apart.
- The system simulates readings from **three sensors**.
- The default sensor noise standard deviations are **0.5, 1.0, and 2.0**.
- Weighted-average fusion uses inverse noise variance to weight valid sensor readings.
- The one-dimensional Kalman filter processes valid sensor measurements over time.
- Sensor dropouts are represented by readings marked as invalid.
- RMSE is calculated against the known trajectory. Sensor RMSE uses valid readings only.
- If there are no valid readings or estimates for an RMSE calculation, the corresponding result is marked unavailable and the display shows **N/A**, rather than reporting a misleading zero.
- The display option shows up to the first **10 samples** and reports RMSE values when they have been calculated.
- The experiment option compares low, medium, and high noise/dropout settings and restores the original sensor settings afterward.

## Data Structures and Encapsulation

The `Reading` structure stores one sensor measurement. It contains:
- `value`: the measured position.
- `valid`: whether the reading is valid or represents a sensor dropout.

The `SystemState` class stores information shared by the project tasks, including trajectory data, sensor readings and settings, fusion estimates, and RMSE results. Its data members are **private**. Public getter and setter methods provide access to the data, so the task files can share and update system information without directly accessing the class's internal members. RMSE validity flags are used to distinguish a real result from a calculation with no valid samples.

## Testing

Select menu option **8** to run the built-in tests. The test suite checks:

1. Trajectory generation creates 50 time and position values.
2. Each sensor produces one reading per time step.
3. Weighted-average estimates match the true trajectory when sensor noise is zero.
4. The Kalman filter produces an estimate for each time step.
5. Weighted-average RMSE is zero for perfect estimates.
6. Kalman RMSE is zero for perfect measurements.
7. Sensor RMSE is unavailable when all sensor readings are dropped.
8. Fusion RMSE is unavailable when no valid measurements exist.
9. Fusion RMSE is unavailable when the estimate arrays are missing.
10. The complete sensor-fusion pipeline integrates successfully.

The test option prints a pass/fail result for each check and a final test count.

## Project Files

| File | Purpose |
|---|---|
| `main.cpp` | Menu, input handling, and task selection |
| `state.h` | Shared `Reading` and `SystemState` definitions |
| `trajectory.h/.cpp` | T1: generates the object's trajectory |
| `sensors.h/.cpp` | T2: simulates readings from all three sensors |
| `fusion.h/.cpp` | T3: weighted-average sensor fusion |
| `kalman.h/.cpp` | T4: Kalman filter |
| `analysis.h/.cpp` | T5: RMSE calculations |
| `display.h/.cpp` | T6: displays readings and results |
| `experiments.h/.cpp` | T7: noise and dropout experiments |
| `tests.h/.cpp` | T8: integration and edge-case tests |
| `Makefile` | Build instructions |
| `design.md` | System design, task organization, and data flow |

## Team

- **Afraa:** T1, T2, T5, and T7
- **Lena:** T3, T4, and T6; Iteration 4 project leader
- **Team:** T8, testing, and integration

