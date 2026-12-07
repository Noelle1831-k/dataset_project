#include "common.hpp"

using namespace std;
using namespace engine;

size_t JournalLog::size() const {
    return entries.size();
}

void JournalLog::record(const string &kind, const string &name,
                        const Snapshot *before, i64 income, i64 incomeEntries) {
    JournalEntry entry;
    entry.kind = kind;
    entry.name = name;
    entry.income = income;
    entry.incomeEntries = incomeEntries;
    if (before != nullptr) {
        entry.hasBefore = true;
        entry.before = *before;
    }
    entries.push_back(entry);
}

pair<i64, i64> JournalLog::rollback(size_t steps, Registry &repo) {
    i64 income = 0;
    i64 incomeEntries = 0;
    for (size_t step = 0; step < steps; ++step) {
        if (entries.empty()) {
            break;
        }
        JournalEntry entry = entries.back();
        entries.pop_back();
        income = entry.income;
        incomeEntries = entry.incomeEntries;
        if (!entry.hasBefore) {
            repo.drop(entry.name);
        } else {
            repo.restore(entry.before);
        }
    }
    return make_pair(income, incomeEntries);
}
