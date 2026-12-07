#include "app.hpp"

Snapshot::Snapshot() {
    existed = false;
    iid = 0;
    sev = 0;
    risk = 0;
    state = "";
}

Snapshot::Snapshot(bool existedFlag, const Item *item, int id) {
    existed = existedFlag;
    iid = id;
    if (item == nullptr) {
        sev = 0;
        risk = 0;
        asset = "";
        state = "";
    } else {
        sev = item->sev;
        risk = item->risk;
        asset = item->asset;
        state = item->state;
    }
}

Item Snapshot::toItem() const {
    return Item{iid, sev, risk, asset, state};
}

History::History() {
    limit = HISTORY_LIMIT;
}

void History::record(bool existed, const Item *item, int iid) {
    if (static_cast<int>(entries.size()) >= limit) {
        entries.erase(entries.begin());
    }
    entries.push_back(Snapshot(existed, item, iid));
}

std::string History::undo(Store &store) {
    if (entries.empty()) {
        return "ERR HISTORY";
    }
    Snapshot snap = entries.back();
    entries.pop_back();
    int idx = store.find(snap.iid);
    Item removed;
    if (idx >= 0) {
        store.removeAt(idx, removed);
    }
    if (snap.existed) {
        std::string code = store.insert(snap.toItem());
        if (code != "") {
            return code;
        }
    }
    return "OK UNDO " + std::to_string(static_cast<int>(entries.size()));
}

int History::size() const {
    return static_cast<int>(entries.size());
}
