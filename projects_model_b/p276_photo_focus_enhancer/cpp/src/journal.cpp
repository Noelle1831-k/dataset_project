#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Journal::Journal() : limit_(static_cast<size_t>(JOURNAL_LIMIT)) {}

size_t Journal::record(const string &ident, const vector<i64> &samples) {
    deque<vector<i64>> &stack = frames_[ident];
    stack.push_back(samples);
    while (stack.size() > limit_) {
        stack.pop_front();
    }
    return stack.size();
}

size_t Journal::depth(const string &ident) const {
    auto position = frames_.find(ident);
    if (position == frames_.end()) {
        return 0;
    }
    return position->second.size();
}

bool Journal::undo(const string &ident, i64 steps, vector<i64> &out) {
    auto position = frames_.find(ident);
    if (position == frames_.end() || steps < 1
        || steps > static_cast<i64>(position->second.size())) {
        return false;
    }
    for (i64 step = 0; step < steps; ++step) {
        out = position->second.back();
        position->second.pop_back();
    }
    return true;
}

bool Journal::forget(const string &ident) {
    return frames_.erase(ident) > 0;
}

}  // namespace engine
