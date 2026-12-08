#include "common.hpp"

using namespace std;
using namespace engine;

void engine::jrn_reset(Journal &journal) {
    journal.snapshots.clear();
    journal.entries.clear();
}

void engine::jrn_capture(Journal &journal, const Registry &reg) {
    if (journal.snapshots.size() >= MAX_SNAPSHOTS) {
        throw Status::Limit;
    }
    journal.snapshots.push_back(reg);
}

void engine::jrn_record(Journal &journal, const string &action, const string &detail) {
    if (journal.entries.size() >= MAX_ENTRIES) {
        journal.entries.erase(journal.entries.begin());
    }
    i64 seq = journal.entries.empty() ? 1 : journal.entries.back().seq + 1;
    journal.entries.push_back(LogEntry{seq, action, detail});
}

void engine::jrn_rollback(Journal &journal, Registry &reg, i64 steps) {
    if (steps < 1 || static_cast<size_t>(steps) > journal.snapshots.size()) {
        throw Status::Rollback;
    }
    size_t index = journal.snapshots.size() - static_cast<size_t>(steps);
    Registry target = journal.snapshots[index];
    journal.snapshots.erase(journal.snapshots.begin() + static_cast<long>(index),
                            journal.snapshots.end());
    reg = target;
}

void engine::jrn_print_entries(const Journal &journal, i64 limit) {
    cout << "JOURNAL entries=" << journal.entries.size() << "\n";
    size_t count = static_cast<size_t>(min<i64>(limit, journal.entries.size()));
    size_t start = journal.entries.size() - count;
    for (size_t i = start; i < journal.entries.size(); ++i) {
        const auto &entry = journal.entries[i];
        cout << "LOG seq=" << entry.seq << " action=" << entry.action
             << " detail=" << entry.detail << "\n";
    }
}
