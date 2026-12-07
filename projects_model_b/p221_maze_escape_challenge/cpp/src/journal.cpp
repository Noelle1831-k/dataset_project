#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(int run_id, const Saved &saved) {
    stacks_[run_id].push_back(saved);
    records_ += 1;
}

int Journal::depth(int run_id) const {
    auto found = stacks_.find(run_id);
    return found == stacks_.end() ? 0 : static_cast<int>(found->second.size());
}

bool Journal::can_revert(int run_id, int count) const {
    return count >= 1 && depth(run_id) >= count;
}

vector<Saved> Journal::revert(int run_id, int count) {
    vector<Saved> replayed;
    auto found = stacks_.find(run_id);
    if (found == stacks_.end()) {
        return replayed;
    }
    for (int index = 0; index < count; ++index) {
        replayed.push_back(found->second.back());
        found->second.pop_back();
    }
    return replayed;
}

int Journal::total_records() const {
    return records_;
}
