#include "common.hpp"

using namespace std;

namespace engine {

void Journal::push(const string& mid, const MatchSnapshot& snapshot) {
    stacks_[mid].push_back(snapshot);
    checkpoints_ += 1;
}

size_t Journal::depth(const string& mid) const {
    auto found = stacks_.find(mid);
    return found == stacks_.end() ? 0 : found->second.size();
}

size_t Journal::rollback(Match& match, size_t count) {
    auto found = stacks_.find(match.mid);
    if (found == stacks_.end()) {
        return 0;
    }
    vector<MatchSnapshot>& stack = found->second;
    size_t applied = 0;
    while (applied < count && !stack.empty()) {
        restore_match(match, stack.back());
        stack.pop_back();
        applied += 1;
    }
    undos_ += static_cast<i64>(applied);
    return applied;
}

void Journal::drop(const string& mid) {
    stacks_.erase(mid);
}

i64 Journal::total_checkpoints() const {
    return checkpoints_;
}

i64 Journal::total_undos() const {
    return undos_;
}

string Journal::history_line() const {
    ostringstream out;
    out << "JOURNAL checkpoints=" << checkpoints_
        << " undos=" << undos_
        << " tracks=" << stacks_.size();
    return out.str();
}

}  // namespace engine
