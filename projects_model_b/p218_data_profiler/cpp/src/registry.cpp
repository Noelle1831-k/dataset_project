#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Dataset &dataset) {
    if (items_.count(dataset.ident) != 0) {
        return false;
    }
    items_[dataset.ident] = dataset;
    return true;
}

Dataset *Registry::get(const string &ident) {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

const Dataset *Registry::get(const string &ident) const {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &ident) {
    return items_.erase(ident) != 0;
}

vector<Dataset *> Registry::allSorted() {
    vector<Dataset *> result;
    for (auto &entry : items_) {
        result.push_back(&entry.second);
    }
    return result;
}

vector<const Dataset *> Registry::allSorted() const {
    vector<const Dataset *> result;
    for (const auto &entry : items_) {
        result.push_back(&entry.second);
    }
    return result;
}

size_t Registry::size() const {
    return items_.size();
}

i64 Registry::totalSamples() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += static_cast<i64>(entry.second.values.size());
    }
    return total;
}

i64 Registry::missingSamples() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        for (const optional<i64> &value : entry.second.values) {
            if (!value.has_value()) {
                total += 1;
            }
        }
    }
    return total;
}

map<string, Dataset> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const map<string, Dataset> &state) {
    items_ = state;
}
