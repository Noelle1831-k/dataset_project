#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace {

struct FieldSpec {
    const char *name;
    int low;
    int high;
};

const FieldSpec FIELDS[] = {
    {"atoms", 1, 500},
    {"temp", 0, 1000},
    {"pressure", 1, 1000},
    {"catalyst", 0, 100},
};

i64 positive_abs(i64 value) {
    return value < 0 ? -value : value;
}

}  // namespace

i64 engine::dom_clamp(i64 low, i64 high, i64 value) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

i64 engine::dom_floor_div(i64 numerator, i64 denominator) {
    return numerator / denominator;
}

Metrics engine::dom_metrics(int atoms, int temp, int pressure, int catalyst,
                            optional<i64> override_yield) {
    i64 yield_bp =
        (static_cast<i64>(atoms) * 19 + static_cast<i64>(catalyst) * 41 +
         static_cast<i64>(pressure) * 7 + static_cast<i64>(temp) * 3) / 4;
    if (override_yield.has_value()) {
        yield_bp = dom_clamp(0, 10000, override_yield.value());
    } else {
        yield_bp = dom_clamp(0, 10000, yield_bp);
    }
    i64 barrier = max<i64>(1, static_cast<i64>(atoms) * 5 + 220 -
                                  static_cast<i64>(catalyst) * 2 -
                                  static_cast<i64>(temp) / 10);
    i64 stability = 10000 - positive_abs(static_cast<i64>(temp) - 350) * 7 -
                    positive_abs(static_cast<i64>(pressure) - 500) * 3;
    stability = dom_clamp(0, 10000, stability);
    i64 headroom = max<i64>(0, 10000 - barrier * 20);
    i64 score = (yield_bp * 6 + stability * 3 + headroom) / 10;
    i64 energy = (yield_bp * atoms + static_cast<i64>(pressure) * 13) / 100;
    return Metrics{yield_bp, energy, score, stability, barrier};
}

bool engine::dom_field_limits(const string &name, int &low, int &high) {
    for (const FieldSpec &spec : FIELDS) {
        if (name == spec.name) {
            low = spec.low;
            high = spec.high;
            return true;
        }
    }
    return false;
}

Reaction engine::dom_build(const string &ident, int atoms, int temp,
                           int pressure, int catalyst) {
    Reaction reaction;
    reaction.ident = ident;
    reaction.atoms = atoms;
    reaction.temp = temp;
    reaction.pressure = pressure;
    reaction.catalyst = catalyst;
    dom_rebalance(reaction);
    return reaction;
}

void engine::dom_rebalance(Reaction &reaction) {
    reaction.runs = 0;
    reaction.last_yield = 0;
    reaction.last_energy = 0;
    reaction.status = ReactionStatus::Ready;
    Metrics metrics = dom_metrics(reaction.atoms, reaction.temp,
                                  reaction.pressure, reaction.catalyst);
    reaction.last_yield = metrics.yield_bp;
    reaction.last_energy = metrics.energy;
    reaction.score = metrics.score;
}

RunResult engine::dom_simulate(Reaction &reaction, int cycles) {
    Metrics base = dom_metrics(reaction.atoms, reaction.temp, reaction.pressure,
                               reaction.catalyst);
    i64 run_yield = dom_clamp(0, 10000, base.yield_bp + cycles * 37);
    i64 energy = (run_yield * reaction.atoms +
                  static_cast<i64>(reaction.pressure) * 13) / 100 +
                 cycles * 11;
    i64 headroom = max<i64>(0, 10000 - base.barrier * 20);
    i64 score = (run_yield * 6 + base.stability * 3 + headroom) / 10;
    reaction.runs += cycles;
    reaction.last_yield = run_yield;
    reaction.last_energy = energy;
    reaction.score = score;
    reaction.status = ReactionStatus::Simulated;
    return RunResult{run_yield, energy, score};
}
