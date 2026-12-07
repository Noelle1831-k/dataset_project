#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::capture(const vector<Record>& snapshot) {
    history.push_back(snapshot);
    if (history.size() > LIMIT) history.erase(history.begin());
}

size_t JournalLog::depth() const {
    return history.size();
}

bool JournalLog::canRollback(i64 steps) const {
    return steps >= 1 && static_cast<size_t>(steps) <= history.size();
}

bool JournalLog::rollback(Registry& registry, i64 steps) {
    if (history.empty()) return false;
    if (!canRollback(steps)) return false;
    size_t index = history.size() - static_cast<size_t>(steps);
    vector<Record> target = history[index];
    registry.restore(target);
    history.erase(history.begin() + static_cast<ptrdiff_t>(index), history.end());
    return true;
}
