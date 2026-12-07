#include "common.h"

static i64 dom_abs(i64 value) {
    return value < 0 ? -value : value;
}

static i64 dom_max(i64 left, i64 right) {
    return left > right ? left : right;
}

i64 dom_clamp(i64 low, i64 high, i64 value) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

i64 dom_floor_div(i64 numerator, i64 denominator) {
    return numerator / denominator;
}

Metrics dom_metrics(int atoms, int temp, int pressure, int catalyst,
                    bool has_override, i64 override_yield) {
    i64 base = (i64)atoms * 19 + (i64)catalyst * 41 + (i64)pressure * 7 +
               (i64)temp * 3;
    i64 yield_bp = base / 4;
    if (has_override) {
        yield_bp = dom_clamp(0, 10000, override_yield);
    } else {
        yield_bp = dom_clamp(0, 10000, yield_bp);
    }
    i64 barrier = dom_max(1, (i64)atoms * 5 + 220 - (i64)catalyst * 2 -
                                 (i64)temp / 10);
    i64 stability = 10000 - dom_abs((i64)temp - 350) * 7 -
                    dom_abs((i64)pressure - 500) * 3;
    stability = dom_clamp(0, 10000, stability);
    i64 headroom = dom_max(0, 10000 - barrier * 20);
    i64 score = (yield_bp * 6 + stability * 3 + headroom) / 10;
    i64 energy = (yield_bp * atoms + (i64)pressure * 13) / 100;
    Metrics metrics = {yield_bp, energy, score, stability, barrier};
    return metrics;
}

bool dom_field_limits(const char *name, int *low, int *high) {
    static const char *names[] = {"atoms", "temp", "pressure", "catalyst"};
    static const int lows[] = {1, 0, 1, 0};
    static const int highs[] = {500, 1000, 1000, 100};
    for (int index = 0; index < 4; ++index) {
        if (strcmp(name, names[index]) == 0) {
            *low = lows[index];
            *high = highs[index];
            return true;
        }
    }
    return false;
}

void dom_rebalance(Reaction *reaction) {
    reaction->runs = 0;
    reaction->last_yield = 0;
    reaction->last_energy = 0;
    reaction->simulated = 0;
    Metrics metrics = dom_metrics(reaction->atoms, reaction->temp,
                                  reaction->pressure, reaction->catalyst,
                                  false, 0);
    reaction->last_yield = metrics.yield_bp;
    reaction->last_energy = metrics.energy;
    reaction->score = metrics.score;
}

void dom_build(Reaction *reaction, const char *ident, int atoms, int temp,
               int pressure, int catalyst) {
    memset(reaction, 0, sizeof(*reaction));
    strcpy(reaction->ident, ident);
    reaction->atoms = atoms;
    reaction->temp = temp;
    reaction->pressure = pressure;
    reaction->catalyst = catalyst;
    dom_rebalance(reaction);
}

RunResult dom_simulate(Reaction *reaction, int cycles) {
    Metrics base = dom_metrics(reaction->atoms, reaction->temp,
                               reaction->pressure, reaction->catalyst,
                               false, 0);
    i64 run_yield = dom_clamp(0, 10000, base.yield_bp + (i64)cycles * 37);
    i64 energy = (run_yield * reaction->atoms +
                  (i64)reaction->pressure * 13) / 100 + (i64)cycles * 11;
    i64 headroom = dom_max(0, 10000 - base.barrier * 20);
    i64 score = (run_yield * 6 + base.stability * 3 + headroom) / 10;
    reaction->runs += cycles;
    reaction->last_yield = run_yield;
    reaction->last_energy = energy;
    reaction->score = score;
    reaction->simulated = 1;
    RunResult result = {run_yield, energy, score};
    return result;
}
