#ifndef CLUSTER_H
#define CLUSTER_H

#include <vector>
#include <random>
#include <string>

struct SimulationParams {
    int T;
    int k;
    int S;
    double q;
    int minDur;
    int maxDur;
    unsigned seed;
};

struct SimulationStats {
    int appeared = 0;
    int rejected = 0;
    int completed = 0;
    int leftInQueue = 0;
    double avgLoadPct = 0.0;
    int idleTicks = 0;
};

class TClusterSimulator {
private:
    SimulationParams params;
    std::mt19937 rng;
    std::uniform_real_distribution<double> probDist;
    int randomDuration();
public:
    explicit TClusterSimulator(const SimulationParams& p);
    static bool ValidateParams(const SimulationParams& p, std::string& err);
    SimulationStats Run();
};

#endif