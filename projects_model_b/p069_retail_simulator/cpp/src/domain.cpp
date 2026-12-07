#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::clamp_int(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

i64 engine::trunc_div(i64 value, i64 divisor) {
    if (value >= 0) {
        return value / divisor;
    }
    return -((-value) / divisor);
}

i64 engine::inventory_value(const unordered_map<string, Product>& products) {
    i64 total = 0;
    for (const auto& entry : products) {
        total += entry.second.stock * entry.second.cost;
    }
    return total;
}

i64 engine::equity_value(const StoreState& state) {
    return state.capital + inventory_value(state.products);
}

Product engine::build_product(const string& sku, i64 price, i64 cost, i64 stock) {
    Product item;
    item.sku = sku;
    item.price = price;
    item.cost = cost;
    item.stock = stock;
    return item;
}

void engine::validate_bounds(i64 price, i64 cost, i64 stock) {
    if (price < 1 || price > PRICE_MAX || cost < 0 || cost > PRICE_MAX) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    if (stock < 0 || stock > STOCK_MAX) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
}
