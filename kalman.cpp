// kalman.cpp - T4: Kalman filter (Lena)
#include "kalman.h"
#include <iostream>
void kalmanFilter(SystemState& state) {
    if (!state.hasTrajectory() || !state.hasSensorData()) {
        std::cout << "Generate the trajectory and simulate sensors first.\n"; return;
    }
    const double processVariance = 0.05;
    double estimate = state.truth().front(), estimateVariance = 1.0;
    state.kalmanEstimate().clear();
    state.kalmanEstimate().reserve(state.truth().size());
    for (std::size_t i = 0; i < state.truth().size(); ++i) {
        estimateVariance += processVariance;
        for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
            if (i >= state.readings(s).size() || !state.readings(s)[i].valid) continue;
            double measurementVariance = state.noiseStd(s) * state.noiseStd(s);
            if (measurementVariance <= 0.0) measurementVariance = 1e-12;
            double gain = estimateVariance / (estimateVariance + measurementVariance);
            estimate += gain * (state.readings(s)[i].value - estimate);
            estimateVariance *= (1.0 - gain);
        }
        state.kalmanEstimate().push_back(estimate);
    }
    state.rmseComputed() = false;
    std::cout << "[T4] Kalman-filter estimates calculated.\n";
}
