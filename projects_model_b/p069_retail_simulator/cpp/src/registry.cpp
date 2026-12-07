#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry(StoreState& state) : state_(&state) {}

void Registry::attach(StoreState& state) {
    state_ = &state;
}

i64 Registry::count() const {
    return static_cast<i64>(state_->products.size());
}

bool Registry::has(const string& sku) const {
    return state_->products.count(sku) != 0;
}

Product& Registry::get(const string& sku) {
    auto found = state_->products.find(sku);
    if (found == state_->products.end()) {
        throw Fault(Status::NotFound, "ERR NOT_FOUND");
    }
    return found->second;
}

Product& Registry::add(const string& sku, i64 price, i64 cost, i64 stock) {
    if (has(sku)) {
        throw Fault(Status::Exists, "ERR EXISTS");
    }
    if (count() >= PRODUCT_MAX) {
        throw Fault(Status::Limit, "ERR LIMIT");
    }
    Product item = build_product(sku, price, cost, stock);
    auto inserted = state_->products.emplace(sku, item);
    return inserted.first->second;
}

vector<Product*> Registry::sorted_products() {
    vector<Product*> result;
    result.reserve(state_->products.size());
    for (auto& entry : state_->products) {
        result.push_back(&entry.second);
    }
    sort(result.begin(), result.end(), [](const Product* left, const Product* right) {
        return left->sku < right->sku;
    });
    return result;
}

i64 Registry::inventory_value() const {
    return engine::inventory_value(state_->products);
}
