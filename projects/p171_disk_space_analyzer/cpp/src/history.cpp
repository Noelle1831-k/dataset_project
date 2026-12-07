#include "app.hpp"

#include <string>

History::History() {
    opsTotal = 0;
}

void History::push(const HistoryRecord &record) {
    records.push_back(record);
    opsTotal += 1;
    if (records.size() > kHistoryLimit) {
        records.erase(records.begin());
    }
}

int History::depth() const {
    return static_cast<int>(records.size());
}

int History::undo(Store &store, int count) {
    int applied = 0;
    while (applied < count && !records.empty()) {
        HistoryRecord record = records.back();
        records.pop_back();
        if (record.kind == "ADD") {
            store.remove(record.eid);
            store.reclaim(record.eid);
        } else if (record.kind == "UPD") {
            store.setSize(record.eid, record.size);
        } else if (record.kind == "DEL") {
            Entry entry{record.eid, record.size, record.name, record.folder};
            store.restore(entry);
        }
        applied += 1;
    }
    return applied;
}

std::string opUndo(Store &store, History &history, int count) {
    if (history.depth() == 0) {
        return "ERR NOTHING";
    }
    int applied = history.undo(store, count);
    return "OK " + std::to_string(applied);
}
