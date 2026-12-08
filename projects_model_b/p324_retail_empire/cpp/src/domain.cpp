#include "common.hpp"

namespace engine {
using namespace std;

Store dom_make_store(const string &sid, const string &region, i64 cash) {
    Store store;
    store.sid = sid;
    store.region = region;
    store.initial_cash = cash;
    store.cash = cash;
    return store;
}

Sku *dom_get_sku(Store &store, const string &name) {
    auto it = store.items.find(name);
    return it == store.items.end() ? nullptr : &it->second;
}

const Sku *dom_get_sku(const Store &store, const string &name) {
    auto it = store.items.find(name);
    return it == store.items.end() ? nullptr : &it->second;
}

void dom_add_stock(Store &store, const string &name, i64 qty, i64 unit_cost) {
    auto it = store.items.find(name);
    if (it == store.items.end()) {
        store.items.emplace(name, Sku{name, qty, unit_cost, 0});
    } else {
        Sku &item = it->second;
        i64 total_qty = item.qty + qty;
        item.avg_cost = (item.qty * item.avg_cost + qty * unit_cost) / total_qty;
        item.qty = total_qty;
    }
    store.cash -= qty * unit_cost;
}

i64 dom_inventory_value(const Store &store) {
    i64 total = 0;
    for (const auto &entry : store.items) total += entry.second.qty * entry.second.avg_cost;
    return total;
}

i64 dom_stock_units(const Store &store) {
    i64 total = 0;
    for (const auto &entry : store.items) total += entry.second.qty;
    return total;
}

i64 dom_net_profit(const Store &store) {
    return store.cash + dom_inventory_value(store) - store.initial_cash;
}

i64 dom_demand_for(const Sku &item) {
    i64 reference = item.avg_cost * 5 / 2;
    i64 band = reference / 4;
    if (band < 1) band = 1;
    i64 adjust;
    if (item.price <= reference) {
        adjust = (reference - item.price) / band;
    } else {
        adjust = -((item.price - reference) / band);
    }
    i64 demand = 3 + adjust;
    if (demand < 1) demand = 1;
    if (demand > 20) demand = 20;
    return demand;
}

pair<i64, i64> dom_sell_day(Store &store) {
    vector<string> names;
    for (const auto &entry : store.items) names.push_back(entry.first);
    sort(names.begin(), names.end());
    i64 revenue = 0;
    i64 units = 0;
    for (const string &name : names) {
        Sku &item = store.items[name];
        if (item.price <= 0 || item.qty <= 0) continue;
        i64 demand = dom_demand_for(item) + store.lift_bps / 250;
        if (demand < 1) demand = 1;
        if (demand > 20) demand = 20;
        i64 sold = min(item.qty, demand);
        item.qty -= sold;
        revenue += sold * item.price;
        units += sold;
    }
    store.cash += revenue;
    store.revenue += revenue;
    store.units += units;
    return make_pair(revenue, units);
}
} // namespace engine
