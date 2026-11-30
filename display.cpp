// display.cpp - T6: Display results (Lena)
#include "display.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
void displayResults(const SystemState& state) {
    if (!state.hasTrajectory() || !state.hasSensorData()) {
        std::cout << "Run options 1 and 2 first.\n"; return;
    }
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "\nPosition estimates (showing up to 10 of " << state.truth().size() << " samples)\n";
    std::cout << "Step\tTruth\tS1\tS2\tS3\tWeighted\tKalman\n";
    std::size_t count = std::min<std::size_t>(10, state.truth().size());
    for (std::size_t i = 0; i < count; ++i) {
        std::cout << i << '\t' << state.truth()[i];
        for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
            std::cout << '\t';
            if (i < state.readings(s).size() && state.readings(s)[i].valid) std::cout << state.readings(s)[i].value;
            else std::cout << "drop";
        }
        std::cout << '\t';
        if (i < state.weightedEstimate().size()) std::cout << state.weightedEstimate()[i]; else std::cout << "-";
        std::cout << '\t';
        if (i < state.kalmanEstimate().size()) std::cout << state.kalmanEstimate()[i]; else std::cout << "-";
        std::cout << '\n';
    }
    if (state.rmseComputed()) {
        std::cout << "\nRMSE (lower is better)\n";
        for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
            std::cout << "Sensor " << s + 1 << ": ";
            if (state.rmseSensorValid(s)) std::cout << state.rmseSensor(s) << '\n';
            else std::cout << "N/A (no valid readings)\n";
        }
        std::cout << "Weighted average: ";
        if (state.rmseWeightedValid()) std::cout << state.rmseWeighted() << '\n';
        else std::cout << "N/A (no valid readings)\n";
        std::cout << "Kalman filter:    ";
        if (state.rmseKalmanValid()) std::cout << state.rmseKalman() << '\n';
        else std::cout << "N/A (no valid measurements)\n";
    } else std::cout << "\nRun option 5 to calculate RMSE.\n";
}
