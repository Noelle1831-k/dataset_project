#include "app.hpp"

bool Store::exists(int record_id) const {
    return records.find(record_id) != records.end();
}

bool Store::fetch(int record_id, Record &out) const {
    std::map<int, Record>::const_iterator found = records.find(record_id);
    if (found == records.end()) {
        return false;
    }
    out = found->second;
    return true;
}

void Store::add(const Record &record) {
    records[record.id] = record;
}

bool Store::update(const Record &record) {
    std::map<int, Record>::iterator found = records.find(record.id);
    if (found == records.end()) {
        return false;
    }
    found->second = record;
    return true;
}

bool Store::remove(int record_id) {
    return records.erase(record_id) > 0;
}

std::vector<Record> Store::all() const {
    std::vector<Record> result;
    std::map<int, Record>::const_iterator cursor = records.begin();
    while (cursor != records.end()) {
        result.push_back(cursor->second);
        ++cursor;
    }
    return result;
}

int Store::count() const {
    return static_cast<int>(records.size());
}
