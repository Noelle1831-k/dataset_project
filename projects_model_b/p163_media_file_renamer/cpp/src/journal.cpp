#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(const vector<Snapshot> &snapshots) {
    vector<Snapshot> frozen;
    for (const Snapshot &snapshot : snapshots) {
        Snapshot copy = snapshot;
        if (copy.existed) {
            copy.before = cloneFile(snapshot.before);
        }
        frozen.push_back(copy);
    }
    transactions_.push_back(frozen);
}

size_t JournalLog::count() const {
    return transactions_.size();
}

size_t JournalLog::rollback(size_t steps, Registry &registry) {
    if (steps == 0 || transactions_.empty()) {
        return 0;
    }
    size_t actual = min(steps, transactions_.size());
    for (size_t turn = 0; turn < actual; turn += 1) {
        vector<Snapshot> snapshots = transactions_.back();
        transactions_.pop_back();
        for (size_t index = snapshots.size(); index > 0; index -= 1) {
            const Snapshot &snapshot = snapshots[index - 1];
            if (snapshot.existed) {
                registry.restore(snapshot.before);
            } else {
                registry.erase(snapshot.fid);
            }
        }
    }
    return actual;
}
