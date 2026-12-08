#include "common.hpp"

using namespace std;
using namespace engine;

void engine::jrn_record(Journal &journal, const Snapshot &snapshot) {
    journal.entries.push_back(snapshot);
}

int engine::jrn_size(const Journal &journal) {
    return static_cast<int>(journal.entries.size());
}

bool engine::jrn_empty(const Journal &journal) {
    return journal.entries.empty();
}

int engine::jrn_rollback(Journal &journal, Registry &registry, int steps) {
    int reverted = 0;
    while (reverted < steps && !journal.entries.empty()) {
        const Snapshot snapshot = journal.entries.back();
        journal.entries.pop_back();
        reg_restore(registry, snapshot);
        reverted += 1;
    }
    return reverted;
}
