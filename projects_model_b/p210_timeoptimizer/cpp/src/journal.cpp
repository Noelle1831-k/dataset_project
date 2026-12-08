#include "common.hpp"

namespace engine {

using namespace std;

Journal::Journal() {
    snapshots_.push_back({});
}

int Journal::version() const {
    return static_cast<int>(snapshots_.size()) - 1;
}

bool Journal::can_record() const {
    return static_cast<int>(snapshots_.size()) < MAX_VERSIONS;
}

int Journal::record(const vector<Task> &tasks) {
    if (!can_record()) throw DomainException{"LIMIT"};
    vector<Task> snap;
    snap.reserve(tasks.size());
    for (const Task &task : tasks) snap.push_back(dom_clone(task));
    snapshots_.push_back(std::move(snap));
    return version();
}

vector<Task> Journal::restore(int target) const {
    if (target < 0 || target >= static_cast<int>(snapshots_.size())) {
        throw DomainException{"ARG"};
    }
    vector<Task> result;
    result.reserve(snapshots_[target].size());
    for (const Task &task : snapshots_[target]) result.push_back(dom_clone(task));
    return result;
}

}  // namespace engine
