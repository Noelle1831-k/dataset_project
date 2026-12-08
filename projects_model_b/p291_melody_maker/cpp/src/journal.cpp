#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Journal::capture(const Track& track) {
    deque<Track>& stack = stacks_[track.ident];
    if (stack.size() >= kLimit) stack.pop_front();
    stack.push_back(clone_track(track));
    ++captures_;
}

bool Journal::can_rollback(const string& ident) const {
    auto found = stacks_.find(ident);
    return found != stacks_.end() && !found->second.empty();
}

bool Journal::rollback(const string& ident, Track& restored) {
    auto found = stacks_.find(ident);
    if (found == stacks_.end() || found->second.empty()) return false;
    restored = found->second.back();
    found->second.pop_back();
    ++captures_;
    return true;
}

size_t Journal::depth(const string& ident) const {
    auto found = stacks_.find(ident);
    return found == stacks_.end() ? 0 : found->second.size();
}

i64 Journal::total_captures() const {
    return captures_;
}

}  // namespace engine
