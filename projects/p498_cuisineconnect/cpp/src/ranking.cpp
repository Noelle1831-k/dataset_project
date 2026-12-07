// Deterministic multi-key ranking of dishes by revenue and volume.

#include "app.hpp"

static bool beats(const RankRow &left, const RankRow &right) {
    if (left.money != right.money) {
        return left.money > right.money;
    }
    if (left.units != right.units) {
        return left.units > right.units;
    }
    return left.dish_id < right.dish_id;
}

static void insert_sorted(std::vector<RankRow> &rows, const RankRow &row) {
    size_t pos = rows.size();
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (beats(row, rows[i])) {
            pos = i;
            break;
        }
    }
    rows.insert(rows.begin() + static_cast<long>(pos), row);
}

std::vector<RankRow> rank_rows(Store &store, int rid, std::map<int, int> &net) {
    std::map<int, int> units;
    std::map<int, int> money;
    dish_revenue(store, rid, units, money);
    for (std::map<int, int>::iterator it = units.begin(); it != units.end(); ++it) {
        net[it->first] = 0;
    }
    std::vector<Order> orders = sorted_orders(store);
    for (size_t i = 0; i < orders.size(); i += 1) {
        const Order &order = orders[i];
        if (order.rid != rid || order.status == "CANCELED") {
            continue;
        }
        int total = order_subtotal(store, order);
        int gross = 0;
        for (size_t l = 0; l < order.lines.size(); l += 1) {
            gross += store.dishes[order.lines[l].first].price * order.lines[l].second;
        }
        if (gross <= 0) {
            continue;
        }
        for (size_t l = 0; l < order.lines.size(); l += 1) {
            int dish_id = order.lines[l].first;
            int part = (total * store.dishes[dish_id].price * order.lines[l].second) / gross;
            std::map<int, int>::iterator it = net.find(dish_id);
            if (it != net.end()) {
                it->second += part;
            }
        }
    }
    std::vector<RankRow> rows;
    for (std::map<int, int>::iterator it = units.begin(); it != units.end(); ++it) {
        RankRow row;
        row.dish_id = it->first;
        row.units = it->second;
        row.money = net[it->first];
        insert_sorted(rows, row);
    }
    return rows;
}

std::vector<std::string> rank_report(Store &store, int rid, int k) {
    if (store.restaurants.find(rid) == store.restaurants.end()) {
        throw CommandError{"NOTFOUND"};
    }
    if (k < 1) {
        throw CommandError{"ARG"};
    }
    std::map<int, int> net;
    std::vector<RankRow> rows = rank_rows(store, rid, net);
    int limit = k;
    if (limit > static_cast<int>(rows.size())) {
        limit = static_cast<int>(rows.size());
    }
    std::vector<std::string> lines;
    lines.push_back("OK RANK " + std::to_string(rid) + " " + std::to_string(limit));
    for (int pos = 0; pos < limit; pos += 1) {
        const RankRow &row = rows[pos];
        const Dish &dish = store.dishes[row.dish_id];
        lines.push_back("RANK " + std::to_string(pos + 1) + " " +
                        std::to_string(row.dish_id) + " " + dish.name + " " +
                        std::to_string(row.units) + " " + std::to_string(row.money));
    }
    return lines;
}
