#include "app.hpp"

std::string add_record(Store &store, History &history, const Record &record) {
    if (store.exists(record.id)) {
        return "DUP";
    }
    store.add(record);
    history.record("ADD", record.id, nullptr, &record);
    return "";
}

std::string update_record(Store &store, History &history, const Record &record) {
    Record before;
    if (!store.fetch(record.id, before)) {
        return "NOENT";
    }
    store.update(record);
    history.record("UPDATE", record.id, &before, &record);
    return "";
}

std::string delete_record(Store &store, History &history, int record_id) {
    Record before;
    if (!store.fetch(record_id, before)) {
        return "NOENT";
    }
    store.remove(record_id);
    history.record("DELETE", record_id, &before, nullptr);
    return "";
}

std::string undo_last(Store &store, History &history) {
    Snapshot snapshot;
    if (!history.pop(snapshot)) {
        return "EMPTY";
    }
    if (snapshot.kind == "ADD") {
        store.remove(snapshot.id);
    } else if (snapshot.kind == "UPDATE") {
        store.update(snapshot.before);
    } else if (snapshot.kind == "DELETE") {
        store.add(snapshot.before);
    }
    return snapshot.kind;
}

int churn(Store &store, History &history, const std::vector<Record> &additions,
          const std::vector<int> &deletions) {
    int changed = 0;
    for (const Record &record : additions) {
        if (add_record(store, history, record).empty()) {
            changed += 1;
        }
    }
    for (int record_id : deletions) {
        if (delete_record(store, history, record_id).empty()) {
            changed += 1;
        }
    }
    return changed;
}
