#include "cluster.h"
#include "queue.h"
#include <stdexcept>

TClusterSimulator::TClusterSimulator(const SimulationParams& p)
    : params(p), rng(p.seed), probDist(0.0, 1.0) {
}

bool TClusterSimulator::ValidateParams(const SimulationParams& p, std::string& err) {
    if (p.T < 10 || p.T > 1000) { err = "T must be in [10, 1000]"; return false; }
    if (p.k < 1 || p.k > 64) { err = "k must be in [1, 64]"; return false; }
    if (p.S < 5 || p.S > 50) { err = "S must be in [5, 50]"; return false; }
    if (!(p.q > 0.0 && p.q <= 1.0)) { err = "q must be in (0, 1]"; return false; }
    if (p.minDur < 1 || p.maxDur < p.minDur) { err = "bad duration range"; return false; }
    return true;
}

int TClusterSimulator::randomDuration() {
    std::uniform_int_distribution<int> d(params.minDur, params.maxDur);
    return d(rng);
}

SimulationStats TClusterSimulator::Run() {
    SimulationStats st;
    std::vector<int> procs(params.k, -1);
    TQueue<int> queue(params.S);
    long long busyTicksTotal = 0;

    for (int tick = 1; tick <= params.T; ++tick) {
        double r = probDist(rng);
        if (r < params.q) {
            st.appeared++;
            int dur = randomDuration();
            if (!queue.Push(dur)) st.rejected++;
        }
        for (int i = 0; i < params.k; ++i) {
            if (procs[i] > 0) {
                procs[i]--;
                if (procs[i] == 0) { st.completed++; procs[i] = -1; }
            }
        }
        for (int i = 0; i < params.k; ++i) {
            if (procs[i] == -1 && !queue.IsEmpty()) procs[i] = queue.Pop();
        }
        int busy = 0;
        for (int i = 0; i < params.k; ++i) if (procs[i] != -1) busy++;
        busyTicksTotal += busy;
        if (busy == 0) st.idleTicks++;
    }
    st.leftInQueue = queue.Size();
    st.avgLoadPct = 100.0 * (double)busyTicksTotal / ((double)params.T * params.k);
    return st;
}