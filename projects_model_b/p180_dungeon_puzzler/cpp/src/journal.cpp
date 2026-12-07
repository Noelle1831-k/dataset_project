#include "common.hpp"

namespace engine {

using namespace std;

void Journal::clear() {
    entries.clear();
}

void Journal::record(const Snapshot &snap) {
    if (static_cast<i64>(entries.size()) >= JOURNAL_CAP) {
        entries.pop_front();
    }
    entries.push_back(snap);
}

i64 Journal::available() const {
    return static_cast<i64>(entries.size());
}

const Snapshot *Journal::readBack(i64 steps) const {
    if (steps <= 0 || steps > available()) {
        return nullptr;
    }
    const size_t offset = entries.size() - static_cast<size_t>(steps);
    return &entries[offset];
}

void Journal::discard(i64 steps) {
    if (steps <= 0 || steps > available()) {
        return;
    }
    for (i64 i = 0; i < steps; ++i) {
        entries.pop_back();
    }
}

string jrn_apply_rollback(Repository &repo, Journal &journal, i64 n) {
    const i64 avail = journal.available();
    if (n > avail) {
        return "ERR ROLLBACK_RANGE n=" + to_string(n) + " available=" + to_string(avail);
    }
    const Snapshot *snap = journal.readBack(n);
    if (snap == nullptr) {
        return "ERR ROLLBACK_RANGE n=" + to_string(n) + " available=" + to_string(avail);
    }
    const Snapshot copy = *snap;
    repo.restore(copy);
    journal.discard(n);
    return "OK ROLLBACK n=" + to_string(n) + " reverted=" + to_string(n) +
           " turns=" + to_string(repo.turns);
}

}  // namespace engine
