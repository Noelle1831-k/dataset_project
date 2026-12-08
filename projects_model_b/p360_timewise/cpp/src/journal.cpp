#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const unordered_map<string, Task>& image, const string& label) {
    entries_.push_back({label, image});
}

size_t JournalLog::size() const {
    return entries_.size();
}

vector<string> JournalLog::labels() const {
    vector<string> result;
    result.reserve(entries_.size());
    for (const auto& entry : entries_) result.push_back(entry.first);
    return result;
}

pair<int, int> JournalLog::rollback(int amount, TaskRegistry& registry) {
    if (amount < 1 || static_cast<size_t>(amount) > entries_.size()) {
        throw CommandError("RANGE");
    }
    const size_t start = entries_.size() - static_cast<size_t>(amount);
    const auto image = entries_[start].second;
    entries_.erase(entries_.begin() + static_cast<long>(start), entries_.end());
    registry.restore(image);
    return {amount, static_cast<int>(entries_.size())};
}
