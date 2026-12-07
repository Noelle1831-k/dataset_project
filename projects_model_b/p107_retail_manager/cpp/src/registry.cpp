#include "common.hpp"

using namespace std;
using namespace engine;

ProductRegistry ProductRegistry::clone() const {
    ProductRegistry other;
    other.items_ = items_;
    return other;
}

Product *ProductRegistry::find(const string &sku) {
    auto found = items_.find(sku);
    return found == items_.end() ? nullptr : &found->second;
}

const Product *ProductRegistry::find(const string &sku) const {
    auto found = items_.find(sku);
    return found == items_.end() ? nullptr : &found->second;
}

void ProductRegistry::put(const Product &product) {
    items_[product.sku] = product;
}

i64 ProductRegistry::totalStock() const {
    i64 total = 0;
    for (const auto &entry : items_) total += entry.second.qty;
    return total;
}

vector<Product> ProductRegistry::products() const {
    vector<Product> result;
    for (const auto &entry : items_) result.push_back(entry.second);
    return result;
}

Product ProductRegistry::restock(const string &sku, i64 qty, i64 cost, i64 price) {
    Product &product = items_[sku];
    if (product.sku.empty()) product.sku = sku;
    product.qty += qty;
    product.cost = cost;
    product.price = price;
    return product;
}
