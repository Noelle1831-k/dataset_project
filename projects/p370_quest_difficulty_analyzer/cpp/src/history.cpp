#include "app.hpp"

#include <iostream>

static std::vector<Record> records;

static bool applyInverse(Store &store, const Record &record) {
    if (record.op == "ADD") {
        return store.drop(record.qid);
    }
    if (record.op == "UPDATE") {
        Quest *quest = store.find(record.qid);
        if (quest == nullptr) {
            return false;
        }
        quest->restore(record.snap);
        return true;
    }
    if (record.op == "DELETE") {
        return store.markDeleted(record.qid, false);
    }
    return false;
}

void historyReset() {
    records.clear();
}

void recordAdd(const std::string &qid) {
    Record record;
    record.op = "ADD";
    record.qid = qid;
    records.push_back(record);
}

void recordUpdate(const std::string &qid, const Snapshot &snap) {
    Record record;
    record.op = "UPDATE";
    record.qid = qid;
    record.snap = snap;
    records.push_back(record);
}

void recordDelete(const std::string &qid) {
    Record record;
    record.op = "DELETE";
    record.qid = qid;
    records.push_back(record);
}

int historyDepth() {
    return static_cast<int>(records.size());
}

int undoApply(Store &store, long long count) {
    int applied = 0;
    long long remaining = count;
    while (remaining > 0) {
        if (records.empty()) {
            break;
        }
        Record record = records.back();
        records.pop_back();
        if (applyInverse(store, record)) {
            applied += 1;
        }
        remaining -= 1;
    }
    return applied;
}

void cmdUndo(Store &store, const std::vector<std::string> &args) {
    if (args.size() > 1) {
        std::cout << "ERR BAD_ARGS\n";
        return;
    }
    long long count = 1;
    if (args.size() == 1) {
        long long parsed = 0;
        if (!parseUInt(args[0], parsed)) {
            std::cout << "ERR BAD_ARGS\n";
            return;
        }
        if (parsed > MAX_UNDO) {
            std::cout << "ERR RANGE\n";
            return;
        }
        count = parsed;
    }
    int applied = undoApply(store, count);
    std::cout << "UNDO " << applied << "\n";
}
