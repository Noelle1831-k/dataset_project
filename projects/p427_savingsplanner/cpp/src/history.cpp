#include "app.hpp"

History::History() {
}

int History::depth() const {
    return static_cast<int>(records.size());
}

void History::push(const UndoRecord &record) {
    records.push_back(record);
    while (static_cast<int>(records.size()) > MAX_HISTORY) {
        records.erase(records.begin());
    }
}

bool History::pop(UndoRecord &out) {
    if (records.empty()) {
        return false;
    }
    out = records.back();
    records.pop_back();
    return true;
}

UndoRecord make_record(const std::string &kind, const std::string &id, bool existed, const Account *acc) {
    UndoRecord record;
    record.kind = kind;
    record.id = id;
    record.existed = existed;
    if (acc != NULL) {
        record.prior = *acc;
    }
    return record;
}
