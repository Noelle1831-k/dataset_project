#include "../src/common.hpp"
using namespace std;
namespace engine {

Journal::Journal(size_t limit) : limit_(limit) {}

void Journal::record(const Repository& repo, const string& label) {
    snapshots_.push_back(repo.snapshot());
    history_.push_back(label);
    while (snapshots_.size() > limit_) {
        snapshots_.erase(snapshots_.begin());
        if (!history_.empty()) history_.erase(history_.begin());
    }
}

bool Journal::rollback(Repository& repo, i64 steps) {
    if (steps < 1 || static_cast<size_t>(steps) > snapshots_.size()) return false;
    for (i64 index = 0; index < steps; index++) {
        Snapshot state = snapshots_.back();
        snapshots_.pop_back();
        if (!history_.empty()) history_.pop_back();
        repo.restore(state);
        repo.rollbacks += 1;
    }
    history_.push_back("ROLLBACK:" + to_string(steps));
    return true;
}

size_t Journal::depth() const {
    return snapshots_.size();
}
}
