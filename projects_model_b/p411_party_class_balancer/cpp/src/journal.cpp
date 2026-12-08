#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void JournalLog::record(const Registry &registry, const string &label) {
    JournalEntry entry;
    entry.state = registry.snapshot();
    entry.label = label;
    entries.push_back(entry);
}

size_t JournalLog::depth() const {
    return entries.size();
}

size_t JournalLog::rollback(Registry &registry, size_t amount) {
    if (entries.empty()) {
        return 0;
    }
    size_t applied = min(amount, entries.size());
    size_t first = entries.size() - applied;
    auto target = entries[first].state;
    registry.restore(target);
    entries.erase(entries.begin() + static_cast<long>(first), entries.end());
    return applied;
}

vector<string> JournalLog::labels() const {
    vector<string> result;
    for (const auto &entry : entries) {
        result.push_back(entry.label);
    }
    return result;
}

} // namespace engine
