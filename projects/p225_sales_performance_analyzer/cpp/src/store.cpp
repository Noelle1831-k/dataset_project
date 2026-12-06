#include "app.hpp"

Record make_record(int rid, const std::string &rep, const std::string &region, int amount, int units) {
    Record rec;
    rec.id = rid;
    rec.rep = rep;
    rec.region = region;
    rec.amount = amount;
    rec.units = units;
    return rec;
}

void store_init(Store &store) {
    store.records.clear();
    store.peak_size = 0;
}

bool has_record(Store &store, int id) {
    return store.records.find(id) != store.records.end();
}

Record *find_record(Store &store, int id) {
    std::map<int, Record>::iterator it = store.records.find(id);
    if (it == store.records.end()) {
        return nullptr;
    }
    return &it->second;
}

Record require_record(Store &store, int id) {
    Record *rec = find_record(store, id);
    if (rec == nullptr) {
        fail("NOENT");
    }
    return *rec;
}

bool insert_record(Store &store, const Record &rec) {
    if (rec.id < ID_MIN || rec.id > ID_MAX) {
        fail("RANGE");
    }
    if (has_record(store, rec.id)) {
        fail("DUP");
    }
    if (static_cast<int>(store.records.size()) >= MAX_RECORDS) {
        fail("LIMIT");
    }
    store.records[rec.id] = rec;
    int size = static_cast<int>(store.records.size());
    if (size > store.peak_size) {
        store.peak_size = size;
    }
    return true;
}

bool remove_record(Store &store, int id, Record *out) {
    std::map<int, Record>::iterator it = store.records.find(id);
    if (it == store.records.end()) {
        fail("NOENT");
    }
    if (out != nullptr) {
        *out = it->second;
    }
    store.records.erase(it);
    return true;
}

bool replace_record(Store &store, int id, int amount, int units) {
    Record *rec = find_record(store, id);
    if (rec == nullptr) {
        fail("NOENT");
    }
    rec->amount = amount;
    rec->units = units;
    return true;
}

std::vector<int> sorted_ids(Store &store) {
    std::vector<int> ids;
    for (std::map<int, Record>::iterator it = store.records.begin(); it != store.records.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}
