#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog() : entries() {}

void JournalLog::clear() {
    entries.clear();
}

void JournalLog::record(const Snapshot& snapshot) {
    if (entries.size() >= static_cast<size_t>(MAX_SNAPSHOTS)) {
        entries.pop_front();
    }
    entries.push_back(snapshot);
}

bool JournalLog::restore(Registry& registry) {
    if (entries.empty()) {
        return false;
    }
    const Snapshot saved = entries.back();
    entries.pop_back();
    registry.restore(saved);
    return true;
}

std::size_t JournalLog::depth() const {
    return entries.size();
}
