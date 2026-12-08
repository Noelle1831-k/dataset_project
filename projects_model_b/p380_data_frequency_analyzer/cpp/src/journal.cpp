#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const Snapshot &snap, const string &op, const string &ds_id) {
    Entry entry;
    entry.snapshot = snap;
    entry.op = op;
    entry.ds_id = ds_id;
    entries_.push_back(entry);
    audit_.push_back(op);
}

size_t JournalLog::depth() const {
    return entries_.size();
}

string JournalLog::last_op() const {
    if (audit_.empty()) {
        return "-";
    }
    return audit_.back();
}

size_t JournalLog::undo(size_t count, Registry &registry) {
    size_t done = 0;
    while (done < count && !entries_.empty()) {
        const Entry &entry = entries_.back();
        registry.restore(entry.snapshot);
        entries_.pop_back();
        done += 1;
    }
    return done;
}
