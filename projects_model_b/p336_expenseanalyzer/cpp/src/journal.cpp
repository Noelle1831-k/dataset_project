#include "common.hpp"

using namespace std;
using namespace engine;

int Journal::depth() const {
    return static_cast<int>(snapshots.size());
}

void Journal::remember(const unordered_map<string, Expense> &entries, i64 budgetValue) {
    Snapshot saved;
    saved.entries = entries;
    saved.budget = budgetValue;
    snapshots.push_back(std::move(saved));
}

bool Journal::rollback(int steps, Snapshot &saved) {
    if (steps < 1 || steps > depth()) {
        return false;
    }
    size_t index = snapshots.size() - static_cast<size_t>(steps);
    saved = snapshots[index];
    snapshots.erase(snapshots.begin() + static_cast<long>(index), snapshots.end());
    return true;
}

void Journal::clear() {
    snapshots.clear();
}
