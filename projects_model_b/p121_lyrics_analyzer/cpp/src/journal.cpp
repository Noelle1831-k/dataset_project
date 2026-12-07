#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Repository &repo) {
    if (snapshots_.size() >= LIMIT) {
        snapshots_.pop_front();
    }
    snapshots_.push_back(repo.snapshot());
}

size_t Journal::depth() const {
    return snapshots_.size();
}

bool Journal::rollback(size_t steps, Repository &out) {
    if (steps == 0 || steps > snapshots_.size()) {
        return false;
    }
    for (size_t i = 0; i < steps; ++i) {
        out = std::move(snapshots_.back());
        snapshots_.pop_back();
    }
    return true;
}
