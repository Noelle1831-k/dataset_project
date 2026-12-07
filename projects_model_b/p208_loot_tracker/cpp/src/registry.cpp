#include "common.hpp"

using namespace std;
using namespace engine;

Item *engine::Registry::get(const string &id) {
    auto entry = items_.find(id);
    if (entry == items_.end()) return nullptr;
    return &entry->second;
}

const Item *engine::Registry::get(const string &id) const {
    auto entry = items_.find(id);
    if (entry == items_.end()) return nullptr;
    return &entry->second;
}

bool engine::Registry::remove(const string &id) {
    return items_.erase(id) > 0;
}

vector<Item> engine::Registry::ordered() const {
    vector<Item> values;
    values.reserve(items_.size());
    for (const auto &entry : items_) {
        values.push_back(entry.second);
    }
    sort(values.begin(), values.end(), [](const Item &left, const Item &right) {
        return left.id < right.id;
    });
    return values;
}

i64 engine::Registry::totalUnits() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += entry.second.qty;
    }
    return total;
}

i64 engine::Registry::totalWorth() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += entry.second.value;
    }
    return total;
}

i64 engine::Registry::expiredCount(i64 clock) const {
    i64 total = 0;
    for (const auto &entry : items_) {
        if (statusOf(entry.second, clock) == "EXPIRED") total += 1;
    }
    return total;
}

namespace engine {

i64 registryRemaining(const Registry &registry) {
    i64 remaining = kCapacity - registry.size();
    return remaining > 0 ? remaining : 0;
}

vector<Item> registrySnapshot(const Registry &registry) {
    return registry.ordered();
}

const Item *registryFind(const Registry &registry, const string &id) {
    return registry.get(id);
}

}  // namespace engine
