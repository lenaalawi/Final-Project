# Sensor Fusion System

A C++ program that combines readings from three simulated sensors into a single position estimate, using a weighted average and a one-dimensional Kalman filter. The program evaluates the sensor readings and fused estimates using root mean square error (RMSE).

**Team:** Afraa, Lena  
**Project Leader (Iteration 4):** Lena

## Build

Requires a C++17 compiler.

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp trajectory.cpp sensors.cpp fusion.cpp kalman.cpp analysis.cpp display.cpp experiments.cpp tests.cpp -o sensor_fusion
```

Or, if using the Makefile:

```bash
make
```

## Run

```bash
./sensor_fusion
```

## Menu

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
| 9 | Exit | - |

Run options 1 and 2 first. Options 3 and 4 calculate estimates from the simulated sensor readings. Option 5 calculates RMSE, and option 6 displays the readings, estimates, and RMSE values. Option 7 runs noise/dropout experiments and restores the original sensor settings afterward. Option 8 runs the integration tests.

## Implementation notes

- The trajectory contains 50 samples, spaced 0.2 seconds apart.
- The three default sensor noise standard deviations are 0.5, 1.0, and 2.0.
- Weighted-average fusion uses inverse noise variance as each sensor's weight.
- The Kalman filter processes valid sensor measurements sequentially at each time step.
- A sensor reading is marked invalid when a simulated dropout occurs.
- RMSE is calculated against the known trajectory. Sensor RMSE uses valid readings only.

## Files

- `main.cpp`: menu and task selection.
- `state.h`: shared `SystemState` and `Reading` definitions.
- `trajectory.h/.cpp`: T1, generates the object's trajectory.
- `sensors.h/.cpp`: T2, simulates readings from all three sensors.
- `fusion.h/.cpp`: T3, weighted-average sensor fusion.
- `kalman.h/.cpp`: T4, Kalman filter.
- `analysis.h/.cpp`: T5, RMSE calculations.
- `display.h/.cpp`: T6, displays readings and results.
- `experiments.h/.cpp`: T7, noise and dropout experiments.
- `tests.h/.cpp`: T8, integration tests.
- `design.md`: system design, class design, menu, and data flow.

## Team workflow

The task assignments follow the Iteration 4 task table. `state.h` is shared by all tasks, so changes to its fields should be coordinated by the team.
