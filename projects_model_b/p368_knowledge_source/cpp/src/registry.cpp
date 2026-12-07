#include "common.hpp"

using namespace std;
using namespace engine;

Source* Registry::find(const string& id) {
    auto it = data_.find(id);
    return it == data_.end() ? nullptr : &it->second;
}

const Source* Registry::find(const string& id) const {
    auto it = data_.find(id);
    return it == data_.end() ? nullptr : &it->second;
}

void Registry::add(const Source& source) {
    data_[source.id] = source;
}

void Registry::replace(const Source& source) {
    data_[source.id] = source;
}

void Registry::remove(const string& id) {
    data_.erase(id);
}

i64 Registry::count() const {
    return static_cast<i64>(data_.size());
}

vector<Source> Registry::all() const {
    vector<Source> records;
    for (const auto& entry : data_) {
        records.push_back(entry.second);
    }
    return records;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.version = version_;
    state.records = all();
    return state;
}

void Registry::restore(const Snapshot& snapshot) {
    version_ = snapshot.version;
    data_.clear();
    for (const Source& source : snapshot.records) {
        data_[source.id] = source;
    }
}

i64 Registry::bump() {
    version_ += 1;
    return version_;
}

i64 Registry::version() const {
    return version_;
}
