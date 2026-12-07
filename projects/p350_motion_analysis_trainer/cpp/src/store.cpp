#include "app.hpp"

Store::Store() : capacity(MAX_RECORDS) {}

void Store::reset() {
    records.clear();
}

int Store::size() const {
    return (int)records.size();
}

bool Store::contains(int id) const {
    return records.find(id) != records.end();
}

Record *Store::get(int id) {
    std::map<int, Record>::iterator it = records.find(id);
    if (it == records.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::insert(const Record &rec) {
    if ((int)records.size() >= capacity) {
        return false;
    }
    records[rec.id] = rec;
    return true;
}

bool Store::remove(int id) {
    std::map<int, Record>::iterator it = records.find(id);
    if (it == records.end()) {
        return false;
    }
    records.erase(it);
    return true;
}

std::vector<Record> Store::allRecords() const {
    std::vector<Record> out;
    std::map<int, Record>::const_iterator it = records.begin();
    while (it != records.end()) {
        out.push_back(it->second);
        ++it;
    }
    return out;
}

std::vector<Record> Store::bySport(const std::string &sport) const {
    std::vector<Record> out;
    std::map<int, Record>::const_iterator it = records.begin();
    while (it != records.end()) {
        if (it->second.sport == sport) {
            out.push_back(it->second);
        }
        ++it;
    }
    return out;
}
