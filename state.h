// state.h - shared data passed between all tasks.
#ifndef STATE_H
#define STATE_H

#include <vector>

// One measurement from one sensor at one time step.
struct Reading {
    double value = 0.0;
    bool valid = true;
};

// Stores the data shared by the sensor-fusion tasks.
// Data members are private; public accessors provide controlled access.
class SystemState {
public:
    static const int NUM_SENSORS = 3;

    // T1 trajectory data
    std::vector<double>& time() { return time_; }
    const std::vector<double>& time() const { return time_; }
    std::vector<double>& truth() { return truth_; }
    const std::vector<double>& truth() const { return truth_; }

    // T2 sensor data
    std::vector<Reading>& readings(int sensor) { return readings_[sensor]; }
    const std::vector<Reading>& readings(int sensor) const { return readings_[sensor]; }
    double& noiseStd(int sensor) { return noiseStd_[sensor]; }
    double noiseStd(int sensor) const { return noiseStd_[sensor]; }
    double& dropoutProb(int sensor) { return dropoutProb_[sensor]; }
    double dropoutProb(int sensor) const { return dropoutProb_[sensor]; }

    // T3 and T4 estimates
    std::vector<double>& weightedEstimate() { return weightedEstimate_; }
    const std::vector<double>& weightedEstimate() const { return weightedEstimate_; }
    std::vector<double>& kalmanEstimate() { return kalmanEstimate_; }
    const std::vector<double>& kalmanEstimate() const { return kalmanEstimate_; }

    // T5 RMSE results and validity flags
    double& rmseSensor(int sensor) { return rmseSensor_[sensor]; }
    double rmseSensor(int sensor) const { return rmseSensor_[sensor]; }
    double& rmseWeighted() { return rmseWeighted_; }
    double rmseWeighted() const { return rmseWeighted_; }
    double& rmseKalman() { return rmseKalman_; }
    double rmseKalman() const { return rmseKalman_; }
    bool& rmseSensorValid(int sensor) { return rmseSensorValid_[sensor]; }
    bool rmseSensorValid(int sensor) const { return rmseSensorValid_[sensor]; }
    bool& rmseWeightedValid() { return rmseWeightedValid_; }
    bool rmseWeightedValid() const { return rmseWeightedValid_; }
    bool& rmseKalmanValid() { return rmseKalmanValid_; }
    bool rmseKalmanValid() const { return rmseKalmanValid_; }
    bool& rmseComputed() { return rmseComputed_; }
    bool rmseComputed() const { return rmseComputed_; }

    bool hasTrajectory() const { return !truth_.empty(); }
    bool hasSensorData() const { return !readings_[0].empty(); }

private:
    // T1 output
    std::vector<double> time_;
    std::vector<double> truth_;

    // T2 output
    std::vector<Reading> readings_[NUM_SENSORS];
    double noiseStd_[NUM_SENSORS] = {0.5, 1.0, 2.0};
    double dropoutProb_[NUM_SENSORS] = {0.0, 0.0, 0.0};

    // T3 / T4 output
    std::vector<double> weightedEstimate_;
    std::vector<double> kalmanEstimate_;

    // T5 output
    double rmseSensor_[NUM_SENSORS] = {0.0, 0.0, 0.0};
    double rmseWeighted_ = 0.0;
    double rmseKalman_ = 0.0;
    bool rmseSensorValid_[NUM_SENSORS] = {false, false, false};
    bool rmseWeightedValid_ = false;
    bool rmseKalmanValid_ = false;
    bool rmseComputed_ = false;
};

#endif
