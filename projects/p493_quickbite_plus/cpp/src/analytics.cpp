#include "app.hpp"

std::string top_restaurant(Store &store) {
    Restaurant *best = nullptr;
    int best_revenue = -1;
    for (auto &house : store.restaurants) {
        int total = 0;
        for (const auto &record : store.orders) {
            if (record.rid == house.rid) {
                total += record.total;
            }
        }
        if (total <= 0) {
            continue;
        }
        if (total > best_revenue || (total == best_revenue && best != nullptr && house.rid < best->rid)) {
            best = &house;
            best_revenue = total;
        }
    }
    if (best == nullptr) {
        return "-";
    }
    return best->rid;
}

std::string top_dish(Store &store) {
    Dish *best = nullptr;
    int best_qty = 0;
    for (auto &dish : store.dishes) {
        int units = 0;
        for (const auto &record : store.orders) {
            if (record.did == dish.did) {
                units += record.qty;
            }
        }
        if (units <= 0) {
            continue;
        }
        if (units > best_qty || (units == best_qty && best != nullptr && dish.did < best->did)) {
            best = &dish;
            best_qty = units;
        }
    }
    if (best == nullptr) {
        return "-";
    }
    return best->did;
}

std::vector<std::string> stats_lines(Store &store, History &journal) {
    int revenue = store.totals();
    int active = static_cast<int>(store.orders.size());
    int average = 0;
    if (active > 0) {
        average = revenue / active;
    }
    std::string line = "STATS orders=" + std::to_string(store.orders_placed) +
                       " active=" + std::to_string(active) +
                       " revenue=" + std::to_string(revenue) +
                       " avg=" + std::to_string(average) +
                       " top_restaurant=" + top_restaurant(store) +
                       " top_dish=" + top_dish(store) +
                       " actions=" + std::to_string(journal.size());
    std::vector<std::string> lines;
    lines.push_back(line);
    lines.push_back("END 1");
    return lines;
}
