#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record_state(const string &action, const vector<Entry> &state) {
    states_.push_back(state);
    actions_.push_back(action);
}

i64 Journal::depth() const {
    return static_cast<i64>(states_.size());
}

vector<string> Journal::history() const {
    vector<string> rows;
    for (const string &action : actions_) rows.push_back(action);
    return rows;
}

bool Journal::rollback(Registry &repository, i64 steps, i64 &applied) {
    if (steps < 1 || static_cast<size_t>(steps) > states_.size()) return false;
    for (i64 index = 0; index < steps; index += 1) {
        vector<Entry> state = states_.back();
        states_.pop_back();
        actions_.pop_back();
        repository.restore(state);
    }
    applied = steps;
    return true;
}
