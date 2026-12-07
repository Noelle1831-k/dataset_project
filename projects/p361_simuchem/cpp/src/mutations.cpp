#include "app.hpp"

long long computeBarrier(int barrier, int factor) {
    long long scaled = (long long)barrier * (long long)(1000 - factor);
    return scaled / 1000;
}

int computeDelta(const Species &reactant, const Species &catalyst) {
    return reactant.bondEnergy - catalyst.bondEnergy;
}

long long computeActivation(const Species &reactant, const Species &catalyst,
                            int tempC, int pressureKPa, int factor) {
    (void)catalyst;
    long long barrierEff = computeBarrier(reactant.barrier, factor);
    long long thermal = (long long)tempC * 3;
    long long compression = (long long)(pressureKPa / 50);
    return barrierEff + (long long)reactant.entropy + thermal + compression;
}

int computeYield(long long activation) {
    if (activation >= 90000) {
        return 0;
    }
    long long pct = (activation * 100) / 90000;
    if (pct > 100) {
        return 100;
    }
    return (int)pct;
}

long long computeRate(const Species &reactant, const Species &catalyst, long long activation) {
    long long base = (long long)(reactant.atoms + catalyst.atoms) * 1000;
    long long rate = base + activation;
    if (rate > 10000000) {
        return 10000000;
    }
    return rate;
}

string classify(int deltaE) {
    if (deltaE > 0) {
        return "EXERGIC";
    }
    if (deltaE < 0) {
        return "ENDERGIC";
    }
    return "NEUTRAL";
}

bool registerSpecies(Store &st, const string &sid, int atoms, int bond, int entropy, int barrier,
                     Species &previous, bool &hadPrevious) {
    Species *found = getSpecies(st, sid);
    if (found != NULL) {
        previous = *found;
        hadPrevious = true;
    } else {
        hadPrevious = false;
    }
    Species sp;
    sp.sid = sid;
    sp.atoms = atoms;
    sp.bondEnergy = bond;
    sp.entropy = entropy;
    sp.barrier = barrier;
    putSpecies(st, sp);
    return hadPrevious;
}

int simulateRun(Store &st, const string &rid, const string &cid,
                int tempC, int pressureKPa, int factor, RunRecord &out) {
    Species *reactant = getSpecies(st, rid);
    Species *catalyst = getSpecies(st, cid);
    if (reactant == NULL || catalyst == NULL) {
        return 1;
    }
    if ((int)st.runs.size() >= MAX_RUNS) {
        return 2;
    }
    int deltaE = computeDelta(*reactant, *catalyst);
    long long activation = computeActivation(*reactant, *catalyst, tempC, pressureKPa, factor);
    long long rate = computeRate(*reactant, *catalyst, activation);
    int yieldPct = computeYield(activation);
    string verdict = classify(deltaE);
    RunRecord rec;
    rec.runId = st.nextRunId;
    rec.reactant = rid;
    rec.catalyst = cid;
    rec.deltaE = deltaE;
    rec.activation = (int)activation;
    rec.rate = (int)rate;
    rec.yieldPct = yieldPct;
    rec.verdict = verdict;
    addRun(st, rec);
    out = rec;
    return 0;
}
