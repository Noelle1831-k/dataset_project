#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
namespace {
bool valid_id(const string &identifier) {
    if (identifier.empty() || identifier.size() > 31) {
        return false;
    }
    for (char letter : identifier) {
        const bool alpha = (letter >= 'A' && letter <= 'Z') ||
                           (letter >= 'a' && letter <= 'z');
        const bool digit = letter >= '0' && letter <= '9';
        if (!alpha && !digit && letter != '_' && letter != '-') {
            return false;
        }
    }
    return true;
}
}  // namespace

bool dom_instrument(const string &raw, string &canonical) {
    if (raw == "drum" || raw == "bass" || raw == "synth" || raw == "pad") {
        canonical = raw;
        return true;
    }
    return false;
}

bool dom_valid_tempo(i64 tempo) {
    return tempo >= 40 && tempo <= 240;
}

bool dom_valid_steps(i64 steps) {
    return steps >= 4 && steps <= 64 && steps % 4 == 0;
}

string dom_build(const string &id, const string &instrument, i64 tempo,
                 i64 steps, Loop &out) {
    if (!valid_id(id)) {
        return "ARG";
    }
    string canonical;
    if (!dom_instrument(instrument, canonical)) {
        return "ARG";
    }
    if (!dom_valid_tempo(tempo) || !dom_valid_steps(steps)) {
        return "RANGE";
    }
    out.id = id;
    out.instrument = canonical;
    out.tempo = static_cast<int>(tempo);
    out.steps = static_cast<int>(steps);
    out.notes.assign(static_cast<size_t>(steps), -1);
    out.vels.assign(static_cast<size_t>(steps), 0);
    return "";
}

i64 dom_hits(const Loop &loop) {
    i64 total = 0;
    for (int note : loop.notes) {
        if (note >= 0) {
            total += 1;
        }
    }
    return total;
}

i64 dom_density(const Loop &loop) {
    return loop.steps == 0 ? 0 : dom_hits(loop) * 10000 / loop.steps;
}

i64 dom_energy(const Loop &loop) {
    i64 total = 0;
    for (int vel : loop.vels) {
        total += vel;
    }
    return total;
}

void dom_resize(Loop &loop, int tempo, int steps) {
    const size_t keep = static_cast<size_t>(min(loop.steps, steps));
    vector<int> notes(static_cast<size_t>(steps), -1);
    vector<int> vels(static_cast<size_t>(steps), 0);
    for (size_t index = 0; index < keep; ++index) {
        notes[index] = loop.notes[index];
        vels[index] = loop.vels[index];
    }
    loop.tempo = tempo;
    loop.steps = steps;
    loop.notes = std::move(notes);
    loop.vels = std::move(vels);
}
}  // namespace engine
