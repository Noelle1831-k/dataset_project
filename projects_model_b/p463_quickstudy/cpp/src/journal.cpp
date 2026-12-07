#include "common.hpp"

using namespace std;
using namespace engine;

bool JournalLog::push(const string &op, const Summary &snapshot) {
    if (entries.size() >= JOURNAL_MAX) {
        return false;
    }
    JournalEntry entry;
    entry.op = op;
    entry.snapshot = snapshot;
    entries.push_back(entry);
    ++pushes;
    return true;
}

bool JournalLog::pop(JournalEntry &out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    ++pops;
    return true;
}

size_t JournalLog::depth() const {
    return entries.size();
}

void JournalLog::clear() {
    entries.clear();
    pushes = 0;
    pops = 0;
}
