#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const Ninja& ninja) {
    auto result = items_.emplace(ninja.ident, ninja);
    return result.second;
}

Ninja* Registry::get(const string& ident) {
    auto found = items_.find(ident);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

const Ninja* Registry::get(const string& ident) const {
    auto found = items_.find(ident);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

void Registry::put(const Ninja& ninja) {
    items_[ninja.ident] = ninja;
}

bool Registry::remove(const string& ident) {
    auto found = items_.find(ident);
    if (found == items_.end()) {
        return false;
    }
    items_.erase(found);
    return true;
}

vector<Ninja> Registry::all() const {
    vector<Ninja> snapshot;
    snapshot.reserve(items_.size());
    for (const auto& item : items_) {
        snapshot.push_back(item.second);
    }
    return snapshot;
}

pair<i64, i64> Registry::counts() const {
    i64 active = 0;
    for (const auto& item : items_) {
        if (item.second.status == Status::ACTIVE) {
            ++active;
        }
    }
    return {active, static_cast<i64>(items_.size()) - active};
}

size_t Registry::size() const {
    return items_.size();
}

}  // namespace engine
