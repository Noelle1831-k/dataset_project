#include "app.hpp"

void storeInit(Store &store) {
    store.records.clear();
    store.capacity = DEFAULT_CAPACITY;
    store.order = 0;
}

long long storeCount(const Store &store) {
    return (long long)store.records.size();
}

bool storeHas(const Store &store, const std::string &fid) {
    return store.records.find(fid) != store.records.end();
}

Record *storeGet(Store &store, const std::string &fid) {
    std::map<std::string, Record>::iterator it = store.records.find(fid);
    if (it == store.records.end()) {
        return NULL;
    }
    return &it->second;
}

bool storeIsFull(const Store &store) {
    return (long long)store.records.size() >= store.capacity;
}

static void makeRecord(Store &store, const std::string &fid, long long size,
                       const std::string &path) {
    store.order += 1;
    Record rec;
    rec.id = fid;
    rec.size = size;
    rec.path = path;
    rec.ext = extOf(path);
    rec.seq = store.order;
    store.records[fid] = rec;
}

bool storeInsert(Store &store, const std::string &fid, long long size,
                 const std::string &path) {
    if (storeHas(store, fid)) {
        return false;
    }
    if (storeIsFull(store)) {
        return false;
    }
    makeRecord(store, fid, size, path);
    return true;
}

bool storeRestore(Store &store, const std::string &fid, long long size,
                  const std::string &path) {
    if (storeHas(store, fid)) {
        return false;
    }
    makeRecord(store, fid, size, path);
    return true;
}

bool storeRemove(Store &store, const std::string &fid, Record &removed) {
    Record *rec = storeGet(store, fid);
    if (rec == NULL) {
        return false;
    }
    removed = *rec;
    store.records.erase(fid);
    return true;
}

bool storeUpdateSize(Store &store, const std::string &fid, long long size,
                     long long &previous) {
    Record *rec = storeGet(store, fid);
    if (rec == NULL) {
        return false;
    }
    previous = rec->size;
    rec->size = size;
    return true;
}

void storeSetCapacity(Store &store, long long capacity) {
    store.capacity = capacity;
}

long long storeTotal(const Store &store) {
    long long total = 0;
    for (std::map<std::string, Record>::const_iterator it = store.records.begin();
         it != store.records.end();
         ++it) {
        total += it->second.size;
    }
    return total;
}

std::vector<Record> storeAll(const Store &store) {
    std::vector<Record> out;
    for (std::map<std::string, Record>::const_iterator it = store.records.begin();
         it != store.records.end();
         ++it) {
        out.push_back(it->second);
    }
    return out;
}

std::vector<long long> storeSizes(const Store &store) {
    std::vector<long long> out;
    for (std::map<std::string, Record>::const_iterator it = store.records.begin();
         it != store.records.end();
         ++it) {
        out.push_back(it->second.size);
    }
    return out;
}
