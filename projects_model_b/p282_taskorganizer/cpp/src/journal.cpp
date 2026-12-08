#include "common.hpp"
using namespace std;
using namespace engine;

void engine::Journal::record(const Registry &registry, const string &label) {
    snapshots.emplace_back(label, registry.clone());
}

Registry engine::Journal::rollback(int steps) {
    int index = static_cast<int>(snapshots.size()) - 1 - steps;
    if (index < 0) throw CliError("RANGE");
    Registry state = snapshots[static_cast<size_t>(index)].second.clone();
    snapshots.erase(snapshots.begin() + index + 1, snapshots.end());
    return state;
}

size_t engine::Journal::depth() const {
    return snapshots.size();
}

void engine::jrn_append(Journal &journal, const Registry &registry, const string &label) {
    journal.record(registry, label);
}

Registry engine::jrn_revert(Journal &journal, int steps) {
    return journal.rollback(steps);
}

size_t engine::jrn_depth(const Journal &journal) {
    return journal.depth();
}
