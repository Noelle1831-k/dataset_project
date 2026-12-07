#include "app.hpp"

GameState::GameState() {
    ready = false;
    day = 0;
    cash = 0;
    capacity = 0;
    reputation = 0;
    units_sold = 0;
    revenue = 0;
    cogs = 0;
    wages = 0;
    lost = 0;
    stockouts = 0;
}

void GameState::reset(long long start_cash, long long shelf_capacity) {
    ready = true;
    day = 0;
    cash = start_cash;
    capacity = shelf_capacity;
    reputation = 50;
    units_sold = 0;
    revenue = 0;
    cogs = 0;
    wages = 0;
    lost = 0;
    stockouts = 0;
    skus.clear();
    staff.clear();
}

Sku *find_sku(GameState &state, const std::string &sku_id) {
    std::map<std::string, Sku>::iterator it = state.skus.find(sku_id);
    if (it == state.skus.end()) {
        return nullptr;
    }
    return &it->second;
}

Sku make_sku(const std::string &sku_id) {
    Sku sku;
    sku.id = sku_id;
    sku.qty = 0;
    sku.cost = 0;
    sku.price = 0;
    sku.sold = 0;
    sku.revenue = 0;
    sku.cogs = 0;
    sku.stockouts = 0;
    return sku;
}

long long used_capacity(const GameState &state) {
    long long total = 0;
    for (std::map<std::string, Sku>::const_iterator it = state.skus.begin(); it != state.skus.end(); ++it) {
        total += it->second.qty;
    }
    return total;
}

long long staff_count(const GameState &state) {
    return static_cast<long long>(state.staff.size());
}

long long total_wages(const GameState &state) {
    long long total = 0;
    for (std::map<std::string, long long>::const_iterator it = state.staff.begin(); it != state.staff.end(); ++it) {
        total += it->second;
    }
    return total;
}

Snapshot snapshot(const GameState &state) {
    Snapshot snap;
    snap.ready = state.ready;
    snap.day = state.day;
    snap.cash = state.cash;
    snap.capacity = state.capacity;
    snap.reputation = state.reputation;
    snap.units_sold = state.units_sold;
    snap.revenue = state.revenue;
    snap.cogs = state.cogs;
    snap.wages = state.wages;
    snap.lost = state.lost;
    snap.stockouts = state.stockouts;
    snap.skus = state.skus;
    snap.staff = state.staff;
    return snap;
}

void restore(GameState &state, const Snapshot &snap) {
    state.ready = snap.ready;
    state.day = snap.day;
    state.cash = snap.cash;
    state.capacity = snap.capacity;
    state.reputation = snap.reputation;
    state.units_sold = snap.units_sold;
    state.revenue = snap.revenue;
    state.cogs = snap.cogs;
    state.wages = snap.wages;
    state.lost = snap.lost;
    state.stockouts = snap.stockouts;
    state.skus = snap.skus;
    state.staff = snap.staff;
}
