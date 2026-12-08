#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::clear() { entries_.clear(); }

size_t JournalLog::length() const { return entries_.size(); }

void JournalLog::recordAdd(const string &tid) {
    Entry entry;
    entry.kind = "add";
    entry.tid = tid;
    entries_.push_back(entry);
}

void JournalLog::recordProgress(const string &tid, i64 previous) {
    Entry entry;
    entry.kind = "progress";
    entry.tid = tid;
    entry.previous = previous;
    entries_.push_back(entry);
}

void JournalLog::recordRemove(const Task &task, int index) {
    Entry entry;
    entry.kind = "remove";
    entry.index = index;
    entry.task = task;
    entries_.push_back(entry);
}

void JournalLog::rollback(Registry &registry, i64 steps) {
    for (i64 count = 0; count < steps; ++count) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "add") {
            Task *task = registry.find(entry.tid);
            if (task != nullptr) registry.remove(task);
        } else if (entry.kind == "progress") {
            Task *task = registry.find(entry.tid);
            if (task != nullptr) task->progress = entry.previous;
        } else {
            registry.insert(entry.index, entry.task);
        }
    }
}
