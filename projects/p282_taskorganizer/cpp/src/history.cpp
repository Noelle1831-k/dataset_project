#include "app.hpp"

static const std::size_t DEPTH = 100;

void pushRecord(Journal &journal, const std::string &id, bool existed, const Task *old) {
    if (journal.records.size() >= DEPTH) {
        journal.records.erase(journal.records.begin());
    }
    Record record;
    record.id = id;
    record.existed = existed;
    if (old == NULL) {
        record.old.id = "";
        record.old.prio = 0;
        record.old.dur = 0;
        record.old.start = 0;
        record.old.deadline = 0;
        record.old.progress = 0;
        record.old.tag = "";
    } else {
        record.old = *old;
    }
    journal.records.push_back(record);
}

std::string undoLast(Store &store, Journal &journal) {
    if (journal.records.empty()) {
        return "";
    }
    Record record = journal.records.back();
    journal.records.pop_back();
    if (!record.existed) {
        removeTask(store, record.id);
        return record.id;
    }
    if (record.old.id.empty()) {
        return "";
    }
    if (findTask(store, record.id) == NULL) {
        if (!insertTask(store, record.old)) {
            return "";
        }
    } else {
        replaceTask(store, record.id, record.old);
    }
    return record.id;
}
