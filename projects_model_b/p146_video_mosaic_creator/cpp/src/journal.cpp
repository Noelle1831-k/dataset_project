#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Snapshot &snap) {
    entries.push_back(snap);
}

i64 Journal::depth() const {
    return static_cast<i64>(entries.size());
}

bool Journal::isEmpty() const {
    return entries.empty();
}

bool Journal::rollback(i64 steps, Snapshot &out) {
    if (steps < 1 || steps > depth()) {
        return false;
    }
    for (i64 i = 0; i < steps; ++i) {
        out = entries.back();
        entries.pop_back();
    }
    return true;
}
