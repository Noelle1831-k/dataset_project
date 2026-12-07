#include "common.hpp"

using namespace std;
using namespace engine;

Dataset *Registry::find(const string &ident) {
    auto iterator = items_.find(ident);
    return iterator == items_.end() ? nullptr : &iterator->second;
}

const Dataset *Registry::find(const string &ident) const {
    auto iterator = items_.find(ident);
    return iterator == items_.end() ? nullptr : &iterator->second;
}

void Registry::put(const Dataset &dataset) {
    if (!contains(dataset.ident) && items_.size() >= 64) throw DomainError("FULL");
    items_[dataset.ident] = dataset;
}

bool Registry::remove(const string &ident) {
    return items_.erase(ident) > 0;
}

bool Registry::contains(const string &ident) const {
    return items_.find(ident) != items_.end();
}

size_t Registry::count() const {
    return items_.size();
}

vector<Dataset> Registry::all() const {
    vector<Dataset> datasets;
    for (const auto &entry : items_) datasets.push_back(entry.second);
    sort(datasets.begin(), datasets.end(), [](const Dataset &left, const Dataset &right) {
        return left.ident < right.ident;
    });
    return datasets;
}

vector<string> Registry::sorted_ids() const {
    vector<string> ids;
    for (const auto &entry : items_) ids.push_back(entry.first);
    sort(ids.begin(), ids.end());
    return ids;
}
