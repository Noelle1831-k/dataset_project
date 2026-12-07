#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record(const string& op, const string& eid, const Workspace* prev) {
    JournalEntry entry;
    entry.op = op;
    entry.eid = eid;
    if (prev != nullptr) {
        entry.hasPrev = true;
        entry.prev = *prev;
    }
    entries.push_back(entry);
    if (entries.size() > 20000) {
        entries.pop_front();
    }
}

bool Journal::pop(JournalEntry& out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

size_t Journal::size() const {
    return entries.size();
}

string Journal::lastOp() const {
    if (entries.empty()) {
        return "NONE";
    }
    return entries.back().op;
}

void Journal::clear() {
    entries.clear();
}

}  // namespace engine
