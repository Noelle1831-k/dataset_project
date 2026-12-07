#include "common.hpp"

using namespace std;
using namespace engine;

SearchIndex::SearchIndex(const JournalLog &journal) : journal_(journal) {}

i64 SearchIndex::count(const string &field, const string &value) const {
    i64 hits = 0;
    const vector<JournalLog::Entry> &rows = journal_.entries();
    for (size_t i = 0; i < rows.size(); ++i) {
        const JournalLog::Entry &entry = rows[i];
        if (field == "kind" && entry.kind == value) {
            hits += 1;
        } else if (field == "team" && entry.team == value) {
            hits += 1;
        } else if (field == "mode" && entry.mode == value) {
            hits += 1;
        }
    }
    return hits;
}

i64 SearchIndex::scan_range(i64 low, i64 high) const {
    i64 hits = 0;
    const vector<JournalLog::Entry> &rows = journal_.entries();
    for (size_t i = 0; i < rows.size(); ++i) {
        if (rows[i].tick >= low && rows[i].tick <= high) {
            hits += 1;
        }
    }
    return hits;
}

bool SearchIndex::matches(const string &field, const string &value,
                          const Registry &registry) const {
    if (field == "team") {
        return registry.has(value);
    }
    if (field == "mode") {
        return value == "LENIENT" || value == "STANDARD" || value == "STRICT";
    }
    if (field == "kind") {
        return value == "FLAG" || value == "STEP" || value == "INIT" || value == "UNDO";
    }
    return false;
}
