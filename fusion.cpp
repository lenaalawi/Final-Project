// fusion.cpp - T3: Weighted-average sensor fusion (Lena)
#include "fusion.h"
#include <iostream>
void weightedAverage(SystemState& state) {
    if (!state.hasTrajectory() || !state.hasSensorData()) {
        std::cout << "Generate the trajectory and simulate sensors first.\n"; return;
    }
    state.weightedEstimate().assign(state.truth().size(), 0.0);
    for (std::size_t i = 0; i < state.truth().size(); ++i) {
        double weightedSum = 0.0, totalWeight = 0.0;
        for (int s = 0; s < SystemState::NUM_SENSORS; ++s) {
            if (i >= state.readings(s).size() || !state.readings(s)[i].valid) continue;
            double variance = state.noiseStd(s) * state.noiseStd(s);
            if (variance <= 0.0) variance = 1e-12;
            double weight = 1.0 / variance;
            weightedSum += weight * state.readings(s)[i].value;
            totalWeight += weight;
        }
        state.weightedEstimate()[i] = totalWeight > 0.0
            ? weightedSum / totalWeight : state.truth()[i];
    }
    state.rmseComputed() = false;
    std::cout << "[T3] Weighted-average estimates calculated.\n";
}
