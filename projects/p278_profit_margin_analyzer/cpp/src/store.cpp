#include "app.hpp"

#include <cmath>

long long trunc_div(long long numerator, long long denominator) {
    if (denominator == 0) {
        return 0;
    }
    long long magnitude = std::llabs(numerator) / std::llabs(denominator);
    if ((numerator < 0) != (denominator < 0)) {
        return -magnitude;
    }
    return magnitude;
}

long long margin_bp(long long revenue, long long cost) {
    long long profit = revenue - cost;
    return trunc_div(profit * 10000LL, revenue);
}

long long Product::profit() const {
    return revenue - cost;
}

long long Product::margin() const {
    return margin_bp(revenue, cost);
}

Snapshot::Snapshot()
    : revenue(0), cost(0), valid(false) {}

Snapshot::Snapshot(const Product &product)
    : pid(product.pid),
      name(product.name),
      revenue(product.revenue),
      cost(product.cost),
      category(product.category),
      valid(true) {}

bool Store::add(const Product &product) {
    if (items.find(product.pid) != items.end()) {
        return false;
    }
    items.emplace(product.pid, product);
    return true;
}

Product *Store::get(const std::string &pid) {
    std::map<std::string, Product>::iterator it = items.find(pid);
    return it == items.end() ? nullptr : &it->second;
}

const Product *Store::get(const std::string &pid) const {
    std::map<std::string, Product>::const_iterator it = items.find(pid);
    return it == items.end() ? nullptr : &it->second;
}

bool Store::remove(const std::string &pid, Product &removed) {
    std::map<std::string, Product>::iterator it = items.find(pid);
    if (it == items.end()) {
        return false;
    }
    removed = it->second;
    items.erase(it);
    return true;
}

void Store::replace(const Snapshot &snapshot) {
    Product product;
    product.pid = snapshot.pid;
    product.name = snapshot.name;
    product.revenue = snapshot.revenue;
    product.cost = snapshot.cost;
    product.category = snapshot.category;
    items[snapshot.pid] = product;
}

void Store::restore(const Snapshot &snapshot) {
    replace(snapshot);
}

std::vector<Product> Store::values() const {
    std::vector<Product> result;
    for (std::map<std::string, Product>::const_iterator it = items.begin(); it != items.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

std::size_t Store::count() const {
    return items.size();
}
