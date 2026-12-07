#include "common.hpp"

using namespace std;

namespace engine {

void jrn_push(Journal &jrn, const string &verb, const Snapshot &state) {
    JournalEntry entry;
    entry.verb = verb;
    entry.state = state;
    jrn.entries.push_back(entry);
    while (jrn.entries.size() > MAX_JOURNAL) {
        jrn.entries.pop_front();
        jrn.dropped += 1;
    }
}

void jrn_pop(Journal &jrn) {
    if (!jrn.entries.empty()) {
        jrn.entries.pop_back();
    }
}

size_t jrn_size(const Journal &jrn) {
    return jrn.entries.size();
}

bool jrn_rollback(Journal &jrn, i64 n, Snapshot &out) {
    if (n < 1 || static_cast<size_t>(n) > jrn.entries.size()) {
        return false;
    }
    size_t index = jrn.entries.size() - static_cast<size_t>(n);
    out = jrn.entries[index].state;
    jrn.entries.erase(jrn.entries.begin() + static_cast<long>(index), jrn.entries.end());
    return true;
}

}  // namespace engine
