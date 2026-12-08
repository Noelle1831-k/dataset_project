#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    states.clear();
    entries.clear();
}

void Journal::push(const Snapshot &state, const Entry &entry) {
    states.push_back(state);
    entries.push_back(entry);
}

bool Journal::can_undo() const {
    return !states.empty();
}

Status Journal::pop(Snapshot &state, Entry &entry) {
    if (states.empty()) {
        return Status::Empty;
    }
    state = states.back();
    entry = entries.back();
    states.pop_back();
    entries.pop_back();
    return Status::Ok;
}

i64 Journal::count() const {
    return static_cast<i64>(entries.size());
}

Status Journal::last(Entry &entry) const {
    if (entries.empty()) {
        return Status::NotFound;
    }
    entry = entries.back();
    return Status::Ok;
}

Entry engine::build_entry(
    i64 turn, int r1, int c1, int r2, int c2,
    i64 gain, i64 combo, i64 score) {
    Entry entry;
    entry.turn = turn;
    entry.r1 = r1;
    entry.c1 = c1;
    entry.r2 = r2;
    entry.c2 = c2;
    entry.gain = gain;
    entry.combo = combo;
    entry.score = score;
    return entry;
}

string engine::render_last(const Entry &entry) {
    return "move=" + to_string(entry.turn) + " at=" + to_string(entry.r1) +
           "," + to_string(entry.c1) + ">" + to_string(entry.r2) + "," +
           to_string(entry.c2) + " gain=" + to_string(entry.gain) +
           " combo=" + to_string(entry.combo) + " score=" + to_string(entry.score);
}
