// sensors.cpp - T2: Sensors simulation (Afraa)
#include "sensors.h"
#include <iostream>
#include <random>
void simulateSensors(SystemState& state) {
    if (!state.hasTrajectory()) { std::cout << "Generate the trajectory first (option 1).\n"; return; }
    std::random_device rd; std::mt19937 generator(rd());
    std::uniform_real_distribution<double> chance(0.0, 1.0);
    for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
        state.readings[s].clear();
        std::normal_distribution<double> noise(0.0, state.noiseStd[s]);
        for (double actualPosition : state.truth) {
            Reading reading;
            reading.valid = chance(generator) >= state.dropoutProb[s];
            reading.value = reading.valid ? actualPosition + noise(generator) : 0.0;
            state.readings[s].push_back(reading);
        }
    }
    state.weightedEstimate.clear(); state.kalmanEstimate.clear(); state.rmseComputed = false;
    std::cout << "[T2] Simulated readings for all three sensors.\n";
}
