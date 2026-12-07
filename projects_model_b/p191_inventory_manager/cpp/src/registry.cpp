#include "common.hpp"

namespace engine {
using namespace std;

void Registry::add(const Item &item) {
    if (items.find(item.sku) != items.end()) {
        throw EngineError(Status::Dup);
    }
    items.emplace(item.sku, item);
}

Item *Registry::find(const string &sku) {
    auto found = items.find(sku);
    return found == items.end() ? nullptr : &found->second;
}

Item &Registry::get(const string &sku) {
    auto found = items.find(sku);
    if (found == items.end()) {
        throw EngineError(Status::NotFound);
    }
    return found->second;
}

void Registry::put(const Item &item) {
    items[item.sku] = item;
}

void Registry::remove(const string &sku) {
    items.erase(sku);
}

vector<Item> Registry::sortedItems() const {
    vector<Item> result;
    result.reserve(items.size());
    for (const auto &entry : items) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(),
         [](const Item &left, const Item &right) { return left.sku < right.sku; });
    return result;
}

size_t Registry::count() const {
    return items.size();
}

i64 Registry::totalUnits() const {
    i64 total = 0;
    for (const auto &entry : items) {
        total += entry.second.stock;
    }
    return total;
}

i64 Registry::totalValue() const {
    i64 total = 0;
    for (const auto &entry : items) {
        total += entry.second.value();
    }
    return total;
}

int Registry::lowCount() const {
    int total = 0;
    for (const auto &entry : items) {
        if (entry.second.stock > 0 && entry.second.stock <= entry.second.reorder) {
            ++total;
        }
    }
    return total;
}

int Registry::outCount() const {
    int total = 0;
    for (const auto &entry : items) {
        if (entry.second.stock == 0) {
            ++total;
        }
    }
    return total;
}

}  // namespace engine
