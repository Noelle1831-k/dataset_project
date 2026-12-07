#include "app.hpp"

#include <algorithm>

using namespace std;

namespace app {

size_t Series::length() const {
    return values.size();
}

int Series::latest() const {
    return values.back();
}

const Series *Store::find(int ident) const {
    auto it = items.find(ident);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

Series *Store::find(int ident) {
    auto it = items.find(ident);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::create(int ident, const string &name, const vector<int> &values) {
    if (items.count(ident) > 0 || items.size() >= static_cast<size_t>(MAX_SERIES)) {
        return false;
    }
    Series series;
    series.id = ident;
    series.name = name;
    series.values = values;
    items[ident] = series;
    return true;
}

bool Store::erase(int ident) {
    auto it = items.find(ident);
    if (it == items.end()) {
        return false;
    }
    items.erase(it);
    return true;
}

bool Store::take(int ident, Series &out) {
    auto it = items.find(ident);
    if (it == items.end()) {
        return false;
    }
    out = it->second;
    items.erase(it);
    return true;
}

bool Store::restore(const Series &series) {
    if (items.count(series.id) > 0 || items.size() >= static_cast<size_t>(MAX_SERIES)) {
        return false;
    }
    items[series.id] = series;
    return true;
}

size_t Store::total_points() const {
    size_t total = 0;
    for (const auto &entry : items) {
        total += entry.second.length();
    }
    return total;
}

vector<const Series *> Store::ordered() const {
    vector<const Series *> result;
    for (const auto &entry : items) {
        result.push_back(&entry.second);
    }
    return result;
}

}  // namespace app
