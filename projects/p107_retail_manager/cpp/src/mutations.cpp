#include "app.hpp"

std::string stock(GameState &state, const std::string &sku_id, long long qty, long long unit_cost) {
    if (!state.ready) {
        return "STATE";
    }
    if (!valid_id(sku_id)) {
        return "ARG";
    }
    if (!in_range(qty, 1, MAX_QTY)) {
        return "ARG";
    }
    if (!in_range(unit_cost, 1, MAX_COST)) {
        return "ARG";
    }
    Sku *sku = find_sku(state, sku_id);
    long long used = used_capacity(state);
    if (used + qty > state.capacity) {
        return "CAPACITY";
    }
    long long total = qty * unit_cost;
    if (total > state.cash) {
        return "CASH";
    }
    if (sku == nullptr) {
        Sku created = make_sku(sku_id);
        created.qty = qty;
        created.cost = unit_cost;
        state.skus[sku_id] = created;
    } else {
        long long old_qty = sku->qty;
        long long old_cost = sku->cost;
        sku->cost = (old_qty * old_cost + qty * unit_cost) / (old_qty + qty);
        sku->qty = old_qty + qty;
    }
    state.cash -= total;
    return "";
}

std::string set_price(GameState &state, const std::string &sku_id, long long price) {
    if (!state.ready) {
        return "STATE";
    }
    if (!valid_id(sku_id)) {
        return "ARG";
    }
    if (!in_range(price, 1, MAX_PRICE)) {
        return "ARG";
    }
    Sku *sku = find_sku(state, sku_id);
    if (sku == nullptr) {
        return "NO_SKU";
    }
    sku->price = price;
    return "";
}

std::string staff(GameState &state, const std::string &emp_id, long long wage) {
    if (!state.ready) {
        return "STATE";
    }
    if (!valid_id(emp_id)) {
        return "ARG";
    }
    if (!in_range(wage, 0, MAX_WAGE)) {
        return "ARG";
    }
    if (wage == 0) {
        if (state.staff.find(emp_id) == state.staff.end()) {
            return "NO_EMP";
        }
        state.staff.erase(emp_id);
        return "";
    }
    if (state.staff.find(emp_id) == state.staff.end() && staff_count(state) >= MAX_STAFF) {
        return "LIMIT";
    }
    state.staff[emp_id] = wage;
    return "";
}
