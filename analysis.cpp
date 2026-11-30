// analysis.cpp - T5: RMSE calculation (Afraa)
#include "analysis.h"
#include <cmath>
#include <iostream>
void calculateRMSE(SystemState& state) {
    if (!state.hasTrajectory() || !state.hasSensorData()) {
        std::cout << "Generate the trajectory and simulate sensors first.\n"; return;
    }
    double squaredErrors[SystemState::NUM_SENSORS] = {0.0, 0.0, 0.0};
    int validCounts[SystemState::NUM_SENSORS] = {0, 0, 0};
    double weightedError = 0.0, kalmanError = 0.0;
    int weightedCount = 0, kalmanCount = 0;
    bool hasKalmanMeasurement = false;
    for (std::size_t i = 0; i < state.truth().size(); ++i) {
        bool hasMeasurementAtStep = false;
        for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
            if (i < state.readings(s).size() && state.readings(s)[i].valid) {
                double error = state.readings(s)[i].value - state.truth()[i];
                squaredErrors[s] += error * error;
                ++validCounts[s];
                hasMeasurementAtStep = true;
            }
        }
        hasKalmanMeasurement = hasKalmanMeasurement || hasMeasurementAtStep;
        // Do not score the weighted fallback-to-truth as a sensor estimate.
        if (hasMeasurementAtStep && i < state.weightedEstimate().size()) {
            double error = state.weightedEstimate()[i] - state.truth()[i];
            weightedError += error * error;
            ++weightedCount;
        }
        // A Kalman estimate is scoreable only after at least one real measurement.
        if (hasKalmanMeasurement && i < state.kalmanEstimate().size()) {
            double error = state.kalmanEstimate()[i] - state.truth()[i];
            kalmanError += error * error;
            ++kalmanCount;
        }
    }
    for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
        state.rmseSensorValid(s) = validCounts[s] > 0;
        state.rmseSensor(s) = state.rmseSensorValid(s)
            ? std::sqrt(squaredErrors[s] / validCounts[s]) : 0.0;
    }
    state.rmseWeightedValid() = weightedCount > 0;
    state.rmseWeighted() = state.rmseWeightedValid()
        ? std::sqrt(weightedError / weightedCount) : 0.0;
    state.rmseKalmanValid() = kalmanCount > 0;
    state.rmseKalman() = state.rmseKalmanValid()
        ? std::sqrt(kalmanError / kalmanCount) : 0.0;
    state.rmseComputed() = true;
    std::cout << "[T5] RMSE values calculated.\n";
}
