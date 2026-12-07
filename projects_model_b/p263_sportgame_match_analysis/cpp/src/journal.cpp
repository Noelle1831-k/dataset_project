#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::push(const Snapshot& snapshot) {
    entries.push_back(snapshot);
    if (static_cast<int>(entries.size()) > JOURNAL_CAPACITY) {
        entries.erase(entries.begin());
    }
}

i64 Journal::size() const {
    return static_cast<i64>(entries.size());
}

void Journal::clear() {
    entries.clear();
}

string Journal::rollback(Registry& reg, i64 n) {
    if (entries.empty()) {
        return "EMPTY_JOURNAL";
    }
    if (n < 1 || n > static_cast<i64>(entries.size())) {
        return "RANGE";
    }
    for (i64 step = 0; step < n; step += 1) {
        Snapshot snapshot = entries.back();
        entries.pop_back();
        reg.restore(snapshot);
    }
    rollback_ops += n;
    return "";
}
