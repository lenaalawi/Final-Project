// experiments.cpp - T7: Noise and dropout experiments (Afraa)
#include "experiments.h"
#include "sensors.h"
#include "fusion.h"
#include "kalman.h"
#include "analysis.h"
#include <iostream>
void runExperiments(SystemState& state) {
    if (!state.hasTrajectory()) { std::cout << "Generate the trajectory first (option 1).\n"; return; }
    double originalNoise[SystemState::NUM_SENSORS], originalDropout[SystemState::NUM_SENSORS];
    for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
        originalNoise[s] = state.noiseStd(s); originalDropout[s] = state.dropoutProb(s);
    }
    std::cout << "\nNoise/dropout experiment results (RMSE)\nCase\tWeighted\tKalman\n";
    const double noiseLevels[] = {0.5, 1.0, 2.0};
    const double dropoutLevels[] = {0.0, 0.2, 0.4};
    for (int test = 0; test < 3; ++test) {
        for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
            state.noiseStd(s) = noiseLevels[test] * (s + 1);
            state.dropoutProb(s) = dropoutLevels[test];
        }
        simulateSensors(state); weightedAverage(state); kalmanFilter(state); calculateRMSE(state);
        std::cout << (test == 0 ? "Low" : test == 1 ? "Medium" : "High")
                  << '\t' << state.rmseWeighted() << '\t' << state.rmseKalman() << '\n';
    }
    for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
        state.noiseStd(s) = originalNoise[s]; state.dropoutProb(s) = originalDropout[s];
    }
    simulateSensors(state); weightedAverage(state); kalmanFilter(state); calculateRMSE(state);
    std::cout << "Original sensor settings restored.\n";
}
