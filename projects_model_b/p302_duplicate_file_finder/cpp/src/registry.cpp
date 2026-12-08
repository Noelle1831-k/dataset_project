#include "common.hpp"
using namespace std;
using namespace engine;

bool Repository::contains(const string &id) const { return items_.find(id) != items_.end(); }
const FileRecord *Repository::get(const string &id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}
void Repository::add(const FileRecord &record) { items_[record.id] = record; ++addedTotal_; }
void Repository::replace(const FileRecord &record) { items_[record.id] = record; }
void Repository::remove(const string &id) { items_.erase(id); }
size_t Repository::size() const { return items_.size(); }

vector<FileRecord> Repository::activeRecords() const {
    vector<FileRecord> records;
    for (const auto &entry : items_) records.push_back(entry.second);
    sort(records.begin(), records.end(), [](const FileRecord &a, const FileRecord &b) { return a.id < b.id; });
    return records;
}

Snapshot Repository::snapshot() const { return items_; }
void Repository::restore(const Snapshot &snapshot) { items_ = snapshot; }
