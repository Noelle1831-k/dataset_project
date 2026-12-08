#include "common.hpp"
using namespace std;
using namespace engine;

static void restore_one(Registry &registry, vector<Snapshot> &history) {
    registry.restore(history.back());
    history.pop_back();
}

void JournalLog::capture(const Registry &registry) {
    history_.push_back(registry.snapshot());
}

bool JournalLog::rollback(Registry &registry, size_t steps) {
    if (steps < 1 || steps > history_.size()) return false;
    for (size_t index = 0; index < steps; index += 1) {
        restore_one(registry, history_);
    }
    return true;
}

size_t JournalLog::remaining() const {
    return history_.size();
}
