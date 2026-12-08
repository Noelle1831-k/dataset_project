#include "common.hpp"

using namespace std;
using namespace engine;

Series *Registry::create(const Series &series) {
    items_[series.ident] = series;
    return &items_[series.ident];
}

Series *Registry::get(const string &ident) {
    auto found = items_.find(ident);
    if (found == items_.end()) { return nullptr; }
    return &found->second;
}

const Series *Registry::get(const string &ident) const {
    auto found = items_.find(ident);
    if (found == items_.end()) { return nullptr; }
    return &found->second;
}

bool Registry::remove(const string &ident) {
    return items_.erase(ident) > 0;
}

void Registry::clear() {
    items_.clear();
}

vector<string> Registry::ids() const {
    vector<string> result;
    for (const auto &entry : items_) {
        result.push_back(entry.first);
    }
    return result;
}

vector<Series *> Registry::series() {
    vector<Series *> result;
    for (auto &entry : items_) {
        result.push_back(&entry.second);
    }
    return result;
}

vector<const Series *> Registry::series() const {
    vector<const Series *> result;
    for (const auto &entry : items_) {
        result.push_back(&entry.second);
    }
    return result;
}

size_t Registry::count() const {
    return items_.size();
}

i64 Registry::pointTotal() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += static_cast<i64>(entry.second.points.size());
    }
    return total;
}
