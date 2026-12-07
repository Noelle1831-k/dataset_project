#include "common.hpp"
using namespace std;
using namespace engine;

Snapshot Registry::snapshot() const {
    return items_;
}

void Registry::restore(const Snapshot &state) {
    items_ = state;
}

void Registry::add(const Product &product) {
    if (items_.find(product.pid) != items_.end()) {
        throw ProtocolError("EXISTS", "duplicate product");
    }
    items_[product.pid] = product;
}

void Registry::put(const Product &product) {
    items_[product.pid] = product;
}

void Registry::remove(const string &pid) {
    auto found = items_.find(pid);
    if (found == items_.end()) {
        throw ProtocolError("NOT_FOUND", "unknown product");
    }
    items_.erase(found);
}

const Product *Registry::get(const string &pid) const {
    auto found = items_.find(pid);
    return found == items_.end() ? nullptr : &found->second;
}

vector<Product> Registry::all() const {
    vector<string> keys;
    keys.reserve(items_.size());
    for (const auto &entry : items_) {
        keys.push_back(entry.first);
    }
    sort(keys.begin(), keys.end());
    vector<Product> products;
    products.reserve(keys.size());
    for (const string &key : keys) {
        products.push_back(items_.at(key));
    }
    return products;
}

size_t Registry::count() const {
    return items_.size();
}

size_t Registry::in_stock_count() const {
    size_t result = 0;
    for (const auto &entry : items_) {
        if (entry.second.stock > 0) {
            ++result;
        }
    }
    return result;
}

i64 Registry::total_inventory_value() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += entry.second.price * entry.second.stock;
    }
    return total;
}
