#include "common.hpp"
using namespace std;
using namespace engine;

static const size_t JOURNAL_LIMIT = 64;

void Journal::record(const Registry& repo) {
    if (snapshots.size() >= JOURNAL_LIMIT) snapshots.pop_front();
    snapshots.push_back(repo.snapshot());
}

void Journal::discardLast() {
    if (!snapshots.empty()) snapshots.pop_back();
}

size_t Journal::depth() const {
    return snapshots.size();
}

bool Journal::undo(Registry& repo, int steps) {
    if (steps < 1 || snapshots.size() < static_cast<size_t>(steps)) return false;
    unordered_map<i64, Shape> state;
    for (int count = 0; count < steps; ++count) {
        state = snapshots.back();
        snapshots.pop_back();
    }
    repo.restore(state);
    return true;
}
