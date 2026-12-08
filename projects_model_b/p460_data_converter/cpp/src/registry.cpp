#include "common.hpp"

using namespace std;
using namespace engine;

Dataset *Registry::get(const string &id) {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

const Dataset *Registry::get(const string &id) const {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::add(Dataset dataset) {
    if (static_cast<int>(items.size()) >= MAX_DATASETS) return false;
    const string id = dataset.id;
    items.emplace(id, std::move(dataset));
    return true;
}

bool Registry::remove(const string &id) {
    return items.erase(id) > 0;
}

int Registry::count() const {
    return static_cast<int>(items.size());
}
