#include "common.hpp"

using namespace std;
using namespace engine;

size_t Journal::depth() const { return entries.size(); }

bool Journal::isEmpty() const { return entries.empty(); }

void Journal::record(const string &action, const string &id, const Snapshot &snapshot) {
    JournalEntry entry;
    entry.action = action;
    entry.id = id;
    for (const SnapshotFrame &frame : snapshot) {
        entry.frames.push_back(SnapshotFrame{frame.id, cloneFlow(frame.flow)});
    }
    entries.push_back(entry);
}

Status Journal::pop(JournalEntry &out) {
    if (entries.empty()) {
        return Status::Empty;
    }
    out = entries.back();
    entries.pop_back();
    return Status::Ok;
}
