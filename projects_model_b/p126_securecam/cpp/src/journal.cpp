#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const string &action, const Snapshot &snapshot) {
    entries_.push_back({action, snapshot});
    if (entries_.size() > HISTORY_LIMIT) {
        entries_.pop_front();
    }
}

size_t JournalLog::depth() const {
    return entries_.size();
}

bool JournalLog::canRollback(int steps) const {
    return steps >= 1 && static_cast<size_t>(steps) <= entries_.size();
}

int JournalLog::rollback(Registry &registry, int steps) {
    int applied = 0;
    while (applied < steps && !entries_.empty()) {
        Snapshot state = entries_.back().state;
        entries_.pop_back();
        registry.restore(state);
        applied += 1;
    }
    return applied;
}

string JournalLog::lastAction() const {
    return entries_.empty() ? "" : entries_.back().action;
}

} // namespace engine
