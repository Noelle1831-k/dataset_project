// Aggregate statistics: totals, integer mean/median and peak slot detection.

#include "app.hpp"

int median_of(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> ordered;
    for (size_t i = 0; i < values.size(); i += 1) {
        size_t pos = ordered.size();
        for (size_t j = 0; j < ordered.size(); j += 1) {
            if (values[i] < ordered[j]) {
                pos = j;
                break;
            }
        }
        ordered.insert(ordered.begin() + static_cast<long>(pos), values[i]);
    }
    size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    int low = ordered[mid - 1];
    int high = ordered[mid];
    return (low + high) / 2;
}

std::pair<int, int> peak_slot(const std::vector<Order> &orders) {
    std::map<int, int> counts;
    for (size_t i = 0; i < orders.size(); i += 1) {
        const Order &order = orders[i];
        if (order.status == "CANCELED") {
            continue;
        }
        if (order.slot < 0) {
            continue;
        }
        if (counts.find(order.slot) != counts.end()) {
            counts[order.slot] += 1;
        } else {
            counts[order.slot] = 1;
        }
    }
    int best_slot = -1;
    int best_count = 0;
    for (std::map<int, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second > best_count) {
            best_count = it->second;
            best_slot = it->first;
        }
    }
    return std::pair<int, int>(best_slot, best_count);
}

std::vector<std::string> stats_report(Store &store, int rid, bool scoped) {
    std::string scope = "ALL";
    if (scoped) {
        if (store.restaurants.find(rid) == store.restaurants.end()) {
            throw CommandError{"NOTFOUND"};
        }
        scope = std::to_string(rid);
    }
    std::vector<Order> all = sorted_orders(store);
    std::vector<Order> orders;
    for (size_t i = 0; i < all.size(); i += 1) {
        if (scoped && all[i].rid != rid) {
            continue;
        }
        orders.push_back(all[i]);
    }
    std::vector<Order> active;
    int revenue = 0;
    int units = 0;
    for (size_t i = 0; i < orders.size(); i += 1) {
        if (orders[i].status == "CANCELED") {
            continue;
        }
        active.push_back(orders[i]);
        revenue += order_total(store, orders[i]);
        units += order_units(orders[i]);
    }
    int mean = 0;
    if (!active.empty()) {
        mean = revenue / static_cast<int>(active.size());
    }
    std::vector<int> totals;
    for (size_t i = 0; i < active.size(); i += 1) {
        totals.push_back(order_total(store, active[i]));
    }
    int median = median_of(totals);
    std::pair<int, int> peak = peak_slot(active);
    std::string peak_text = "-";
    if (peak.first >= 0) {
        peak_text = std::to_string(peak.first);
    }
    std::vector<std::string> lines;
    lines.push_back("OK STATS " + scope + " orders=" + std::to_string(orders.size()) +
                    " active=" + std::to_string(active.size()) +
                    " units=" + std::to_string(units) +
                    " revenue=" + std::to_string(revenue) +
                    " avg=" + std::to_string(mean) +
                    " median=" + std::to_string(median) +
                    " peak=" + peak_text +
                    " peakcount=" + std::to_string(peak.second));
    return lines;
}
