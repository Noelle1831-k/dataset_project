#include "common.hpp"
using namespace std;
using namespace engine;

ImageRecord *Registry::find(const string &ident) {
    auto it = items_.find(ident);
    return it == items_.end() ? nullptr : &it->second;
}

const ImageRecord *Registry::find(const string &ident) const {
    auto it = items_.find(ident);
    return it == items_.end() ? nullptr : &it->second;
}

bool Registry::add(const ImageRecord &record) {
    auto result = items_.emplace(record.ident, record);
    if (!result.second) {
        return false;
    }
    mutations_ += 1;
    return true;
}

bool Registry::remove(const string &ident) {
    if (items_.erase(ident) == 0) {
        return false;
    }
    mutations_ += 1;
    return true;
}

vector<ImageRecord> Registry::values() const {
    vector<ImageRecord> rows;
    rows.reserve(items_.size());
    for (const auto &entry : items_) {
        rows.push_back(entry.second);
    }
    return rows;
}

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

i64 Registry::resizedCount() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        if (entry.second.resized) {
            total += 1;
        }
    }
    return total;
}

vector<ImageRecord> Registry::snapshot() const {
    return values();
}

void Registry::restore(const vector<ImageRecord> &state) {
    items_.clear();
    for (const ImageRecord &record : state) {
        items_[record.ident] = record;
    }
    mutations_ += 1;
}
