#include "app.hpp"

using namespace std;

namespace artstudio {

int Asset::score() const {
    return complexity * 100 + palette * 10 + layer * 5;
}

int Store::count() const {
    return static_cast<int>(items.size());
}

bool Store::contains(int id) const {
    return items.find(id) != items.end();
}

const Asset *Store::get(int id) const {
    auto found = items.find(id);
    if (found == items.end()) {
        return nullptr;
    }
    return &found->second;
}

void Store::insert(const Asset &asset) {
    items[asset.id] = asset;
}

void Store::remove(int id) {
    items.erase(id);
}

Snapshot Store::snapshot() const {
    return items;
}

void Store::restore(const Snapshot &snapshot) {
    items = snapshot;
}

}  // namespace artstudio
