#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::insert(const Record &record) {
    if (items_.count(record.ident) != 0) {
        return false;
    }
    items_[record.ident] = record;
    return true;
}

void Registry::put(const Record &record) {
    items_[record.ident] = record;
}

const Record *Registry::find(const string &ident) const {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::discard(const string &ident) {
    return items_.erase(ident) != 0;
}

vector<Record> Registry::values() const {
    vector<Record> records;
    for (const auto &entry : items_) {
        records.push_back(entry.second);
    }
    return records;
}

size_t Registry::count() const {
    return items_.size();
}
