#include "common.hpp"

namespace engine {
using namespace std;

int jrn_depth(const Journal &journal) {
    return static_cast<int>(journal.snapshots.size());
}

void jrn_record(Journal &journal, const map<string, Color> &state) {
    if (journal.snapshots.size() >= 1000) {
        journal.snapshots.erase(journal.snapshots.begin());
    }
    journal.snapshots.push_back(state);
}

int jrn_rollback(Journal &journal, Registry &reg, int steps) {
    if (steps < 1) {
        throw Fault{"RANGE"};
    }
    if (steps > jrn_depth(journal)) {
        throw Fault{"JOURNAL_DEPTH"};
    }
    for (int count = 0; count < steps; ++count) {
        const map<string, Color> state = journal.snapshots.back();
        journal.snapshots.pop_back();
        reg_restore(reg, state);
    }
    return jrn_depth(journal);
}

}  // namespace engine
