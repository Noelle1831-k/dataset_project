#include "common.hpp"

using namespace std;
using namespace engine;

const size_t JournalLog::CAPACITY;

void JournalLog::capture(const Registry& registry) {
    if (snapshots.size() >= CAPACITY) snapshots.pop_front();
    snapshots.push_back(registry);
}

int JournalLog::size() const {
    return static_cast<int>(snapshots.size());
}

Status JournalLog::rollback(int amount, Registry& state, int& restored) {
    if (snapshots.empty()) return Status::Empty;
    int wanted = min(amount, size());
    Registry replay;
    for (int index = 0; index < wanted; ++index) {
        replay = snapshots.back();
        snapshots.pop_back();
    }
    state = replay;
    restored = wanted;
    return Status::Ok;
}
