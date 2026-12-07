#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::clear() {
    entries.clear();
}

void JournalLog::record(const string &label, const Registry &registry) {
    entries.push_back(JournalEntry{label, registry.snapshot()});
}

string JournalLog::rollback(Registry &registry, int steps, int &depth) {
    if (entries.empty()) {
        depth = 0;
        return "ERR EMPTY";
    }
    size_t amount = static_cast<size_t>(steps);
    if (amount > entries.size()) {
        depth = 0;
        return "ERR RANGE";
    }
    size_t first = entries.size() - amount;
    registry.restore(entries[first].state);
    entries.erase(entries.begin() + static_cast<ptrdiff_t>(first), entries.end());
    depth = static_cast<int>(entries.size());
    return "";
}

int JournalLog::depth() const {
    return static_cast<int>(entries.size());
}
