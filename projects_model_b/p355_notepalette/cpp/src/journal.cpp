#include "common.hpp"

namespace engine {
using namespace std;

void JournalLog::attach(const string& pid) {
    chains_[pid] = deque<vector<Color>>(1, vector<Color>{});
}

void JournalLog::record(const string& pid, const vector<Color>& colors) {
    chains_[pid].push_back(copy_colors(colors));
}

i64 JournalLog::depth(const string& pid) const {
    auto found = chains_.find(pid);
    return found == chains_.end() ? 0 : static_cast<i64>(found->second.size()) - 1;
}

bool JournalLog::rollback(const string& pid, i64 steps, vector<Color>& state) {
    auto found = chains_.find(pid);
    if (found == chains_.end()) return false;
    auto& chain = found->second;
    if (steps < 1 || static_cast<size_t>(steps) >= chain.size()) return false;
    const size_t target = chain.size() - static_cast<size_t>(steps) - 1;
    state = copy_colors(chain[target]);
    while (chain.size() > target + 1) chain.pop_back();
    return true;
}

i64 JournalLog::snapshot_count(const string& pid) const {
    auto found = chains_.find(pid);
    return found == chains_.end() ? 0 : static_cast<i64>(found->second.size());
}

void JournalLog::discard(const string& pid) {
    chains_.erase(pid);
}
}
