// Filtering, range scans and listing renderers for menus and order books.

#include "app.hpp"

static bool order_less(const Order &left, const Order &right) {
    int lu = left.slot < 0 ? 1 : 0;
    int ru = right.slot < 0 ? 1 : 0;
    if (lu != ru) {
        return lu < ru;
    }
    int ls = left.slot < 0 ? 0 : left.slot;
    int rs = right.slot < 0 ? 0 : right.slot;
    if (ls != rs) {
        return ls < rs;
    }
    return left.id < right.id;
}

std::vector<std::string> menu_report(Store &store, int rid) {
    if (store.restaurants.find(rid) == store.restaurants.end()) {
        throw CommandError{"NOTFOUND"};
    }
    std::vector<Dish> dishes = sorted_dishes(store, rid);
    std::vector<std::string> lines;
    lines.push_back("OK MENU " + std::to_string(rid) + " " + std::to_string(dishes.size()));
    for (size_t i = 0; i < dishes.size(); i += 1) {
        const Dish &dish = dishes[i];
        std::string line = "DISH " + std::to_string(dish.id) + " " +
            std::to_string(dish.rid) + " " + dish.name + " " +
            std::to_string(dish.price) + " " + std::to_string(dish.prep) + " " + dish.diet;
        lines.push_back(line);
    }
    return lines;
}

std::vector<std::string> orders_report(Store &store, int rid, const std::string &status) {
    if (store.restaurants.find(rid) == store.restaurants.end()) {
        throw CommandError{"NOTFOUND"};
    }
    std::vector<Order> matches;
    std::vector<Order> all = sorted_orders(store);
    for (size_t i = 0; i < all.size(); i += 1) {
        if (all[i].rid != rid) {
            continue;
        }
        if (status != "ALL" && all[i].status != status) {
            continue;
        }
        matches.push_back(all[i]);
    }
    std::sort(matches.begin(), matches.end(), order_less);
    std::vector<std::string> lines;
    lines.push_back("OK ORDERS " + std::to_string(rid) + " " + std::to_string(matches.size()));
    for (size_t i = 0; i < matches.size(); i += 1) {
        const Order &order = matches[i];
        std::string customs = "-";
        if (!order.customs.empty()) {
            customs = order.customs[0];
            for (size_t c = 1; c < order.customs.size(); c += 1) {
                customs += "," + order.customs[c];
            }
        }
        std::string line = "ORDER " + std::to_string(order.id) + " " +
            std::to_string(order.slot) + " " + order.mode + " " + order.status + " " +
            std::to_string(order_units(order)) + " " +
            std::to_string(order_subtotal(store, order)) + " " +
            std::to_string(order_fee(store, order)) + " " +
            std::to_string(order_total(store, order)) + " " +
            std::to_string(order_prep(store, order)) + " " + customs;
        lines.push_back(line);
    }
    return lines;
}
