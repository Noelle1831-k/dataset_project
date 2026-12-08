#include "common.hpp"

using namespace std;
using namespace engine;

string Config::render() const {
    return "bpm=" + to_string(bpm) + " swing=" + to_string(swing) +
           " quantize=" + to_string(quantize);
}

void Pattern::place(i64 step, i64 velocity) {
    cells[step] = velocity;
}

void Pattern::clear(i64 step) {
    auto found = cells.find(step);
    if (found == cells.end()) throw InputError("EMPTY_STEP", "step is empty");
    cells.erase(found);
}

i64 Pattern::hits() const { return static_cast<i64>(cells.size()); }

i64 Pattern::velocity_sum() const {
    i64 total = 0;
    for (const auto& entry : cells) total += entry.second;
    return total;
}

i64 Pattern::avg_velocity() const {
    const i64 count = hits();
    return count == 0 ? 0 : velocity_sum() / count;
}

i64 Pattern::density() const {
    return steps == 0 ? 0 : hits() * 10000 / steps;
}

i64 Pattern::energy(const Config& config) const {
    return density() + avg_velocity() * 10 + config.swing * 2 + config.bpm / 10;
}

string Pattern::inspect() const {
    i64 first = cells.empty() ? -1 : cells.begin()->first;
    i64 last = cells.empty() ? -1 : cells.rbegin()->first;
    return "PATTERN id=" + ident + " sound=" + sound + " steps=" + to_string(steps) +
           " hits=" + to_string(hits()) + " density=" + to_string(density()) +
           " velocity=" + to_string(avg_velocity()) + " min_step=" + to_string(first) +
           " max_step=" + to_string(last);
}

Pattern engine::build_pattern(const string& ident, const string& sound, i64 steps,
                              i64 velocity) {
    static const vector<string> sounds = {"kick", "snare", "hat", "clap", "tom"};
    if (find(sounds.begin(), sounds.end(), sound) == sounds.end()) {
        throw InputError("BAD_CHOICE", "invalid sound");
    }
    if (steps < 8 || steps > 64) throw InputError("RANGE", "steps must be 8..64");
    if (velocity < 1 || velocity > 127) throw InputError("RANGE", "velocity must be 1..127");
    Pattern pattern;
    pattern.ident = ident;
    pattern.sound = sound;
    pattern.steps = steps;
    pattern.default_velocity = velocity;
    return pattern;
}

i64 engine::validated_step(const Pattern& pattern, i64 step) {
    if (step < 0 || step >= pattern.steps) throw InputError("RANGE", "step outside grid");
    return step;
}
