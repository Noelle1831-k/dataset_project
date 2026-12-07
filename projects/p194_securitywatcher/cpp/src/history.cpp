#include "app.hpp"

void History::push(const Record &rec) {
    records.push_back(rec);
}

std::string History::undo(Store &store) {
    if (records.empty()) {
        return "";
    }
    Record rec = records.back();
    records.pop_back();
    if (rec.action == "ADD") {
        store.erase(rec.id);
    } else if (rec.action == "OBSERVE") {
        Item *item = store.find(rec.id);
        if (item != 0) {
            item->risk = rec.risk;
            item->obs = rec.obs;
            item->status = rec.status;
        }
    } else if (rec.action == "QUARANTINE") {
        Item *item = store.find(rec.id);
        if (item != 0) {
            item->status = rec.status;
        }
    } else if (rec.action == "PURGE") {
        for (std::size_t i = 0; i < rec.touched.size(); ++i) {
            Item *item = store.find(rec.touched[i].first);
            if (item != 0) {
                item->status = rec.touched[i].second;
            }
        }
    }
    return rec.action;
}
