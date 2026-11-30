// trajectory.cpp - T1: Trajectory generation (Afraa)
#include "trajectory.h"
#include <cmath>
#include <iostream>
void generateTrajectory(SystemState& state) {
    const int numberOfSteps = 50;
    const double timeStep = 0.2;
    state.time().clear(); state.truth().clear();
    for (int i = 0; i < numberOfSteps; ++i) {
        double t = i * timeStep;
        state.time().push_back(t);
        state.truth().push_back(10.0 + 2.0 * std::sin(0.5 * t));
    }
    for (int s = 0; s < SystemState::NUM_SENSORS; ++s) state.readings(s).clear();
    state.weightedEstimate().clear(); state.kalmanEstimate().clear();
    state.rmseComputed() = false;
    std::cout << "[T1] Generated " << numberOfSteps << " trajectory points.\n";
}
