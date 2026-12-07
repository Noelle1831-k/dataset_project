#include "common.hpp"

namespace engine {
bool Journal::record(const Experiment &experiment) {
    std::deque<Experiment> &stack = stacks_[experiment.id];
    if (static_cast<int>(stack.size()) >= kHistoryLimit) return false;
    stack.push_back(experiment);
    return true;
}

bool Journal::restore(const std::string &id, Experiment &out) {
    auto it = stacks_.find(id);
    if (it == stacks_.end() || it->second.empty()) return false;
    out = it->second.back();
    it->second.pop_back();
    return true;
}

int Journal::depth(const std::string &id) const {
    auto it = stacks_.find(id);
    return it == stacks_.end() ? 0 : static_cast<int>(it->second.size());
}
}  // namespace engine
