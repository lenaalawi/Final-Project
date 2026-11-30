// tests.cpp - T8: Testing and integration (whole team)
#include "tests.h"
#include "trajectory.h"
#include "sensors.h"
#include "fusion.h"
#include "kalman.h"
#include "analysis.h"
#include <cmath>
#include <iostream>
void runTests(SystemState& state) {
    int passed = 0, total = 0;
    auto check = [&](bool condition, const char* description) {
        ++total;
        if (condition) { ++passed; std::cout << "[PASS] " << description << '\n'; }
        else std::cout << "[FAIL] " << description << '\n';
    };
    SystemState testState;
    generateTrajectory(testState);
    check(testState.time().size() == 50 && testState.truth().size() == 50,
          "trajectory contains 50 time and position values");
    for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
        testState.noiseStd(s) = 0.0; testState.dropoutProb(s) = 0.0;
    }
    simulateSensors(testState);
    bool sizesCorrect = true;
    for (int s = 0; s < SystemState::NUM_SENSORS; ++s)
        sizesCorrect = sizesCorrect && testState.readings(s).size() == testState.truth().size();
    check(sizesCorrect, "each sensor produces one reading per time step");
    weightedAverage(testState);
    bool weightedCorrect = testState.weightedEstimate().size() == testState.truth().size();
    for (std::size_t i = 0; i < testState.truth().size() && weightedCorrect; ++i)
        weightedCorrect = std::fabs(testState.weightedEstimate()[i] - testState.truth()[i]) < 1e-9;
    check(weightedCorrect, "weighted average matches truth when noise is zero");
    kalmanFilter(testState);
    check(testState.kalmanEstimate().size() == testState.truth().size(),
          "Kalman filter produces one estimate per time step");
    calculateRMSE(testState);
    check(testState.rmseComputed() && testState.rmseWeighted() < 1e-9,
          "RMSE is zero for perfect weighted estimates");
    check(testState.rmseKalman() < 1e-9, "Kalman RMSE is zero for perfect measurements");

    // Edge case: no sensor provides any valid measurements.
    for (int s = 0; s < SystemState::NUM_SENSORS; ++s)
        for (Reading& reading : testState.readings(s)) reading.valid = false;
    weightedAverage(testState);
    kalmanFilter(testState);
    calculateRMSE(testState);
    bool noSensorRmse = true;
    for (int s = 0; s < SystemState::NUM_SENSORS; ++s)
        noSensorRmse = noSensorRmse && !testState.rmseSensorValid(s);
    check(noSensorRmse, "sensor RMSE is unavailable when all readings are dropped");
    check(!testState.rmseWeightedValid() && !testState.rmseKalmanValid(),
          "fusion RMSE is unavailable when no valid measurements exist");

    // Edge case: estimates have not been generated.
    testState.weightedEstimate().clear();
    testState.kalmanEstimate().clear();
    calculateRMSE(testState);
    check(!testState.rmseWeightedValid() && !testState.rmseKalmanValid(),
          "fusion RMSE is unavailable when estimates are missing");

    if (!state.hasTrajectory()) generateTrajectory(state);
    if (!state.hasSensorData()) simulateSensors(state);
    weightedAverage(state); kalmanFilter(state); calculateRMSE(state);
    check(state.weightedEstimate().size() == state.truth().size() &&
          state.kalmanEstimate().size() == state.truth().size() && state.rmseComputed(),
          "full sensor-fusion pipeline integrates successfully");
    std::cout << "\nTests passed: " << passed << " / " << total << '\n';
}
