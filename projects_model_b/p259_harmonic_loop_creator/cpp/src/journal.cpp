#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const Loop &loop) {
    stacks_[loop.id].push_back(loop);
}

int Journal::depth(const string &loop_id) const {
    auto found = stacks_.find(loop_id);
    if (found == stacks_.end()) {
        return 0;
    }
    return static_cast<int>(found->second.size());
}

Loop Journal::rollback(const string &loop_id, int steps) {
    auto found = stacks_.find(loop_id);
    if (found == stacks_.end() || found->second.empty()) {
        throw EngineError(Status::Empty, "ERR EMPTY");
    }
    deque<Loop> &stack = found->second;
    if (steps > static_cast<int>(stack.size())) {
        throw EngineError(Status::Range, "ERR RANGE");
    }
    size_t index = stack.size() - static_cast<size_t>(steps);
    Loop snapshot = stack[index];
    stack.erase(stack.begin() + static_cast<long>(index), stack.end());
    return snapshot;
}

void Journal::clear(const string &loop_id) {
    stacks_.erase(loop_id);
}
