#include "common.hpp"

using namespace std;
using namespace engine;

const Series *Registry::find(const string &id) const {
    auto it = items.find(id);
    return it == items.end() ? nullptr : &it->second;
}

Series *Registry::find_mutable(const string &id) {
    auto it = items.find(id);
    return it == items.end() ? nullptr : &it->second;
}

Status Registry::add(const Series &series) {
    if (items.count(series.id) != 0) {
        return Status::Dup;
    }
    if (items.size() >= static_cast<size_t>(MAX_SERIES)) {
        return Status::Limit;
    }
    items.emplace(series.id, series);
    return Status::Ok;
}

bool Registry::remove(const string &id) {
    auto it = items.find(id);
    if (it == items.end()) {
        return false;
    }
    items.erase(it);
    return true;
}

vector<const Series *> Registry::ordered() const {
    vector<const Series *> result;
    result.reserve(items.size());
    for (const auto &entry : items) {
        result.push_back(&entry.second);
    }
    sort(result.begin(), result.end(), [](const Series *left, const Series *right) {
        return left->id < right->id;
    });
    return result;
}

size_t Registry::size() const {
    return items.size();
}

i64 Registry::total_points() const {
    i64 total = 0;
    for (const auto &entry : items) {
        total += static_cast<i64>(entry.second.values.size());
    }
    return total;
}
