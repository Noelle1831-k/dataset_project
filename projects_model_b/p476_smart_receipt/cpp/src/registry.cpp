#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string &identifier) const {
    return items_.count(identifier) != 0;
}

const Receipt *Registry::find(const string &identifier) const {
    auto entry = items_.find(identifier);
    return entry == items_.end() ? nullptr : &entry->second;
}

void Registry::add(const Receipt &receipt) {
    items_[receipt.id] = receipt;
}

void Registry::replace(const Receipt &receipt) {
    items_[receipt.id] = receipt;
}

bool Registry::remove(const string &identifier) {
    return items_.erase(identifier) != 0;
}

vector<const Receipt *> Registry::values() const {
    vector<const Receipt *> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(&entry.second);
    }
    return result;
}

size_t Registry::count() const {
    return items_.size();
}

map<string, Receipt> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const map<string, Receipt> &state) {
    items_ = state;
}
