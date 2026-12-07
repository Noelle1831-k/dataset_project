#include "common.hpp"

using namespace std;
using namespace engine;

size_t Registry::count() const {
    return items_.size();
}

bool Registry::has(const string &id) const {
    return items_.find(id) != items_.end();
}

const Module *Registry::find(const string &id) const {
    const auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::add(const Module &module) {
    if (items_.find(module.id) != items_.end() ||
        items_.size() >= MODULE_CAPACITY) {
        return false;
    }
    items_.emplace(module.id, module);
    ++mutations_;
    return true;
}

void Registry::put(const Module &module) {
    items_[module.id] = module;
    ++mutations_;
}

bool Registry::remove(const string &id) {
    if (items_.erase(id) == 0) {
        return false;
    }
    ++mutations_;
    return true;
}

Snapshot Registry::snapshot(const string &id) const {
    Snapshot result;
    const Module *current = find(id);
    if (current != nullptr) {
        result.present = true;
        result.value = *current;
    }
    return result;
}

void Registry::restore(const string &id, const Snapshot &before) {
    if (before.present) {
        items_[id] = before.value;
    } else {
        items_.erase(id);
    }
}

vector<Module> Registry::list() const {
    vector<Module> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    return result;
}
