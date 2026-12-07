#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr int kMaxJournal = 10000;
}

void Journal::record(vector<Task> snapshot) {
    if (static_cast<int>(entries_.size()) >= kMaxJournal) {
        entries_.erase(entries_.begin());
    }
    entries_.push_back(std::move(snapshot));
}

RewindResult Journal::rewind(int requested) {
    RewindResult result;
    int history = static_cast<int>(entries_.size());
    result.applied = std::min(requested, history);
    if (result.applied == 0) {
        return result;
    }
    int targetIndex = history - result.applied;
    result.target = entries_[static_cast<size_t>(targetIndex)];
    result.hasTarget = true;
    entries_.erase(entries_.begin() + targetIndex, entries_.end());
    return result;
}

int Journal::size() const {
    return static_cast<int>(entries_.size());
}

void Journal::clear() {
    entries_.clear();
}
