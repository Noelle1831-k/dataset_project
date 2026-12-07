#include "common.hpp"
using namespace std;
using namespace engine;

Status Registry::add(const Record &record) {
    if (items_.find(record.id) != items_.end()) return Status::Exists;
    items_[record.id] = record;
    return Status::Ok;
}

void Registry::put(const Record &record) {
    items_[record.id] = record;
}

const Record *Registry::get(i64 id) const {
    auto found = items_.find(id);
    if (found == items_.end()) return nullptr;
    return &found->second;
}

Status Registry::discard(i64 id) {
    auto found = items_.find(id);
    if (found == items_.end()) return Status::NotFound;
    items_.erase(found);
    return Status::Ok;
}

size_t Registry::count() const {
    return items_.size();
}

i64 Registry::totalSize() const {
    i64 total = 0;
    for (const auto &entry : items_) total += entry.second.size;
    return total;
}

vector<Record> Registry::records() const {
    vector<Record> rows;
    for (const auto &entry : items_) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(), compareRecords);
    return rows;
}
