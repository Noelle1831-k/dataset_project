#include "app.h"

long long compute_barrier(int barrier, int factor) {
    long long scaled = (long long)barrier * (long long)(1000 - factor);
    return scaled / 1000;
}

int compute_delta(const Species *reactant, const Species *catalyst) {
    return reactant->bond_energy - catalyst->bond_energy;
}

long long compute_activation(const Species *reactant, const Species *catalyst,
                             int temp_c, int pressure_kpa, int factor) {
    (void)catalyst;
    long long barrier_eff = compute_barrier(reactant->barrier, factor);
    long long thermal = (long long)temp_c * 3;
    long long compression = (long long)(pressure_kpa / 50);
    return barrier_eff + (long long)reactant->entropy + thermal + compression;
}

int compute_yield(long long activation) {
    if (activation >= 90000) {
        return 0;
    }
    long long pct = (activation * 100) / 90000;
    if (pct > 100) {
        return 100;
    }
    return (int)pct;
}

long long compute_rate(const Species *reactant, const Species *catalyst, long long activation) {
    long long base = (long long)(reactant->atoms + catalyst->atoms) * 1000;
    long long rate = base + activation;
    if (rate > 10000000) {
        return 10000000;
    }
    return rate;
}

const char *classify(int delta_e) {
    if (delta_e > 0) {
        return "EXERGIC";
    }
    if (delta_e < 0) {
        return "ENDERGIC";
    }
    return "NEUTRAL";
}

int register_species(Store *st, const char *sid, int atoms, int bond, int entropy,
                     int barrier, Species *previous) {
    Species *found = get_species(st, sid);
    int had_previous = 0;
    if (found != NULL) {
        *previous = *found;
        had_previous = 1;
    }
    Species sp;
    strcpy(sp.sid, sid);
    sp.atoms = atoms;
    sp.bond_energy = bond;
    sp.entropy = entropy;
    sp.barrier = barrier;
    put_species(st, &sp);
    return had_previous;
}

int simulate_run(Store *st, const char *rid, const char *cid, int temp_c,
                 int pressure_kpa, int factor, RunRecord *out) {
    Species *reactant = get_species(st, rid);
    Species *catalyst = get_species(st, cid);
    if (reactant == NULL || catalyst == NULL) {
        return 1;
    }
    if (st->run_count >= MAX_RUNS) {
        return 2;
    }
    int delta_e = compute_delta(reactant, catalyst);
    long long activation = compute_activation(reactant, catalyst, temp_c, pressure_kpa, factor);
    long long rate = compute_rate(reactant, catalyst, activation);
    int yield_pct = compute_yield(activation);
    const char *verdict = classify(delta_e);
    RunRecord rec;
    memset(&rec, 0, sizeof(rec));
    rec.run_id = st->next_run_id;
    strcpy(rec.reactant, rid);
    strcpy(rec.catalyst, cid);
    rec.delta_e = delta_e;
    rec.activation = (int)activation;
    rec.rate = (int)rate;
    rec.yield_pct = yield_pct;
    strcpy(rec.verdict, verdict);
    add_run(st, &rec);
    *out = rec;
    return 0;
}
