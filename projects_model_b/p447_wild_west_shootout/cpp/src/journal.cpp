#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string& action, const Snapshot& image) {
    if (entries.size() >= capacity) {
        entries.pop_front();
    }
    JournalEntry entry;
    entry.action = action;
    entry.image = image;
    entries.push_back(entry);
}

size_t Journal::size() const {
    return entries.size();
}

i64 Journal::rollback(i64 steps, Registry& registry) {
    if (steps < 1 || static_cast<size_t>(steps) > entries.size()) {
        throw DomainError("HISTORY");
    }
    size_t count = static_cast<size_t>(steps);
    const Snapshot& image = entries[entries.size() - count].image;
    registry.restore(image);
    entries.erase(entries.end() - static_cast<long>(count), entries.end());
    return static_cast<i64>(entries.size());
}

vector<string> Journal::actions(size_t limit) const {
    vector<string> labels;
    size_t start = entries.size() > limit ? entries.size() - limit : 0;
    for (size_t index = start; index < entries.size(); ++index) {
        labels.push_back(entries[index].action);
    }
    return labels;
}

void Journal::clear() {
    entries.clear();
}
