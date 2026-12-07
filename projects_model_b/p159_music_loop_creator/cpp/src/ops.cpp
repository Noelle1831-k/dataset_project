#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
Outcome ops_define(Context &context, const string &id,
                   const string &instrument, i64 tempo, i64 steps) {
    Loop loop;
    const string error = dom_build(id, instrument, tempo, steps, loop);
    if (!error.empty()) {
        return Outcome{false, error, ""};
    }
    if (!reg_add(context, loop)) {
        return Outcome{false, "DUPLICATE", ""};
    }
    return Outcome{true, "",
                   "OK DEFINE " + loop.id + " instrument=" + loop.instrument +
                       " tempo=" + to_string(loop.tempo) +
                       " steps=" + to_string(loop.steps) + " hits=0"};
}

Outcome ops_place(Context &context, const string &id, i64 step, i64 note,
                  i64 vel) {
    Loop *loop = reg_find(context, id);
    if (loop == nullptr) {
        return Outcome{false, "NOT_FOUND", ""};
    }
    if (step < 0 || step >= loop->steps || note < 0 || note > 127 ||
        vel < 1 || vel > 127) {
        return Outcome{false, "RANGE", ""};
    }
    const size_t index = static_cast<size_t>(step);
    loop->notes[index] = static_cast<int>(note);
    loop->vels[index] = static_cast<int>(vel);
    return Outcome{true, "",
                   "OK PLACE " + loop->id + " step=" + to_string(step) +
                       " note=" + to_string(note) + " vel=" + to_string(vel) +
                       " hits=" + to_string(dom_hits(*loop))};
}

Outcome ops_clear(Context &context, const string &id, i64 step) {
    Loop *loop = reg_find(context, id);
    if (loop == nullptr) {
        return Outcome{false, "NOT_FOUND", ""};
    }
    if (step < 0 || step >= loop->steps) {
        return Outcome{false, "RANGE", ""};
    }
    const size_t index = static_cast<size_t>(step);
    loop->notes[index] = -1;
    loop->vels[index] = 0;
    return Outcome{true, "",
                   "OK CLEAR " + loop->id + " step=" + to_string(step) +
                       " hits=" + to_string(dom_hits(*loop))};
}

Outcome ops_update(Context &context, const string &id, bool has_tempo,
                   i64 tempo, bool has_steps, i64 steps) {
    Loop *loop = reg_find(context, id);
    if (loop == nullptr) {
        return Outcome{false, "NOT_FOUND", ""};
    }
    if (!has_tempo && !has_steps) {
        return Outcome{false, "ARG", ""};
    }
    const i64 next_tempo = has_tempo ? tempo : loop->tempo;
    const i64 next_steps = has_steps ? steps : loop->steps;
    if (!dom_valid_tempo(next_tempo) || !dom_valid_steps(next_steps)) {
        return Outcome{false, "RANGE", ""};
    }
    dom_resize(*loop, static_cast<int>(next_tempo), static_cast<int>(next_steps));
    return Outcome{true, "",
                   "OK UPDATE " + loop->id + " tempo=" + to_string(loop->tempo) +
                       " steps=" + to_string(loop->steps) +
                       " hits=" + to_string(dom_hits(*loop))};
}
}  // namespace engine
