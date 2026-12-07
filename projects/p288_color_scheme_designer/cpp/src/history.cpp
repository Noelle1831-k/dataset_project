#include "app.hpp"

static const char *ERR_EMPTY = "ERR EMPTY_HISTORY";
static const char *ERR_CORRUPT = "ERR HISTORY_CORRUPT";

bool verifyRecord(const HistoryRecord &record) {
    if (record.op != "ADD" && record.op != "SET" && record.op != "DEL") {
        return false;
    }
    if (record.id.empty()) {
        return false;
    }
    if (record.op != "ADD" && !record.hasPrev) {
        return false;
    }
    return true;
}

std::string applyInverse(Store &store, const HistoryRecord &record) {
    if (record.op == "ADD") {
        Item removed;
        removeItem(store, record.id, removed);
        return "ADD";
    }
    insertItem(store, record.prev);
    if (record.op == "DEL") {
        return "DEL";
    }
    return "SET";
}

std::vector<std::string> undo(Store &store) {
    std::vector<std::string> out;
    HistoryRecord record;
    if (!popHistory(store, record)) {
        out.push_back(ERR_EMPTY);
        return out;
    }
    if (!verifyRecord(record)) {
        out.push_back(ERR_CORRUPT);
        return out;
    }
    std::string op = applyInverse(store, record);
    out.push_back("OK UNDO " + op);
    return out;
}
