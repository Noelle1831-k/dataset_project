#include "app.hpp"

static const std::size_t HISTORY_LIMIT = 64;

static void history_push(std::vector<HistoryRec> &history, const HistoryRec &record) {
    if (history.size() >= HISTORY_LIMIT) {
        history.erase(history.begin());
    }
    history.push_back(record);
}

void history_push_pick(std::vector<HistoryRec> &history, const std::string &cid) {
    HistoryRec record;
    record.kind = "PICK";
    record.cid = cid;
    record.index = 0;
    record.atk = 0;
    record.dfn = 0;
    record.util = 0;
    record.cost = 0;
    history_push(history, record);
}

void history_push_drop(std::vector<HistoryRec> &history, const std::string &cid, int index) {
    HistoryRec record;
    record.kind = "DROP";
    record.cid = cid;
    record.index = index;
    record.atk = 0;
    record.dfn = 0;
    record.util = 0;
    record.cost = 0;
    history_push(history, record);
}

void history_push_update(std::vector<HistoryRec> &history, const ClassItem &item) {
    HistoryRec record;
    record.kind = "UPDATE";
    record.cid = item.cid;
    record.index = 0;
    record.atk = item.atk;
    record.dfn = item.dfn;
    record.util = item.util;
    record.cost = item.cost;
    history_push(history, record);
}

void history_undo(Store &store, std::vector<HistoryRec> &history) {
    if (history.empty()) {
        std::printf("ERR UNDO\n");
        return;
    }
    HistoryRec record = history.back();
    history.pop_back();
    const std::string kind = record.kind;
    if (kind == "PICK") {
        int index = store_party_index(store, record.cid);
        if (index >= 0) {
            store.party.erase(store.party.begin() + index);
        }
    } else if (kind == "DROP") {
        store_insert_party(store, record.cid, record.index);
    } else if (kind == "UPDATE") {
        ClassItem *item = store_find(store, record.cid);
        if (item == nullptr) {
            std::printf("ERR UNDO\n");
            return;
        }
        item->atk = record.atk;
        item->dfn = record.dfn;
        item->util = record.util;
        item->cost = record.cost;
    }
    std::printf("OK UNDO %s id=%s\n", kind.c_str(), record.cid.c_str());
}
