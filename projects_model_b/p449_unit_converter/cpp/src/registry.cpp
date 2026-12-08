#include "common.hpp"
using namespace std;
using namespace engine;

Status engine::Repository::add(const Record& record) {
    if (store_.count(record.id) != 0) {
        return Status::Duplicate;
    }
    store_[record.id] = record;
    return Status::Ok;
}

Record* engine::Repository::find(const string& id) {
    auto it = store_.find(id);
    return it == store_.end() ? nullptr : &it->second;
}

const Record* engine::Repository::find(const string& id) const {
    auto it = store_.find(id);
    return it == store_.end() ? nullptr : &it->second;
}

bool engine::Repository::remove(const string& id) {
    return store_.erase(id) > 0;
}

size_t engine::Repository::count() const {
    return store_.size();
}

vector<Record> engine::Repository::list() const {
    vector<Record> records;
    records.reserve(store_.size());
    for (const auto& item : store_) {
        records.push_back(item.second);
    }
    return records;
}

i64 engine::Repository::total_uses() const {
    i64 total = 0;
    for (const auto& item : store_) {
        total += item.second.uses;
    }
    return total;
}

map<string, Record> engine::Repository::snapshot() const {
    return store_;
}

void engine::Repository::restore(const map<string, Record>& state) {
    store_ = state;
}

Status engine::registry_add(Repository& repository, const Record& record) {
    return repository.add(record);
}

Record* engine::registry_find(Repository& repository, const string& id) {
    return repository.find(id);
}

bool engine::registry_remove(Repository& repository, const string& id) {
    return repository.remove(id);
}

