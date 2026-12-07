#include "common.hpp"
using namespace std;
using namespace engine;

void engine::jrn_record(Journal &journal, const Entry &prior, bool existed) {
    Change change;
    change.existed = existed;
    change.prior = prior;
    journal.changes.push_back(change);
}

int engine::jrn_replay(Registry &registry, Journal &journal, i64 steps) {
    int restored = 0;
    while (restored < steps && !journal.changes.empty()) {
        Change change = journal.changes.back();
        journal.changes.pop_back();
        if (change.existed) {
            reg_put(registry, change.prior);
        } else {
            reg_remove(registry, change.prior.path.empty() ? "" : change.prior.path);
        }
        restored += 1;
    }
    return restored;
}

size_t engine::jrn_depth(const Journal &journal) {
    return journal.changes.size();
}
