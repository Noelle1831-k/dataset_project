#include "common.hpp"

using namespace std;
using namespace engine;

bool Journal::record(const string& kind, const string& territory_id,
                     const Territory* before) {
    if (entries.size() >= kMaxJournal) {
        return false;
    }
    JournalEntry entry;
    entry.kind = kind;
    entry.territory_id = territory_id;
    entry.has_before = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    entries.push_back(entry);
    return true;
}

size_t Journal::available() const {
    return entries.size();
}

vector<JournalEntry> Journal::takeSteps(int steps) {
    vector<JournalEntry> taken;
    for (int index = 0; index < steps && !entries.empty(); ++index) {
        taken.push_back(entries.back());
        entries.pop_back();
    }
    return taken;
}
