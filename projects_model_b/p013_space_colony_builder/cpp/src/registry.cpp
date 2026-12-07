#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

void Registry::add(const Colony &colony) {
    items_[colony.id] = colony;
}

Colony *Registry::find(const string &id) {
    auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

bool Registry::has(const string &id) const {
    return items_.find(id) != items_.end();
}

void Registry::replace(const Colony &colony) {
    items_[colony.id] = colony;
}

vector<Colony *> Registry::allItems() {
    vector<Colony *> result;
    result.reserve(items_.size());
    for (auto &entry : items_) {
        result.push_back(&entry.second);
    }
    return result;
}

size_t Registry::count() const {
    return items_.size();
}

} // namespace engine
