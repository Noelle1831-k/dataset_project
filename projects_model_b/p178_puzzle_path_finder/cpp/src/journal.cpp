#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    entries.clear();
}

void Journal::push(const Snapshot &snap) {
    if (static_cast<int>(entries.size()) >= JOURNAL_DEPTH) {
        entries.pop_front();
    }
    entries.push_back(snap);
}

bool Journal::pop(Snapshot &out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

int Journal::depth() const {
    return static_cast<int>(entries.size());
}

int Journal::replay(int steps, Snapshot &out) {
    int taken = 0;
    while (taken < steps && !entries.empty()) {
        out = entries.back();
        entries.pop_back();
        taken += 1;
    }
    return taken;
}
