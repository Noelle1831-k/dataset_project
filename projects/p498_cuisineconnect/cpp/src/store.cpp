// Entity containers, lookup indexes and the integer pricing model.

#include "app.hpp"

const char *CUSTOM_NAMES[4] = {"EXTRA", "LESS", "SPICY", "NOSALT"};
const int CUSTOM_CENTS[4] = {120, -80, 60, 0};
const int CUSTOM_PREP[4] = {4, -2, 1, 0};
const int MAX_CUSTOMS = 3;
const int MAX_LINES = 5;
const int FEE_NUM = 15;
const int FEE_DEN = 100;
const int PREP_FLOOR = 5;

int custom_index(const std::string &code) {
    for (int i = 0; i < 4; i += 1) {
        if (code == CUSTOM_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

bool valid_diet(const std::string &diet) {
    if (diet == "VEG" || diet == "VEGAN" || diet == "GF") {
        return true;
    }
    if (diet == "HALAL" || diet == "NONE") {
        return true;
    }
    return false;
}

bool valid_mode(const std::string &mode) {
    if (mode == "DELIVERY" || mode == "PICKUP") {
        return true;
    }
    return false;
}

std::vector<Dish> sorted_dishes(Store &store, int rid) {
    std::vector<Dish> out;
    for (std::map<int, Dish>::iterator it = store.dishes.begin(); it != store.dishes.end(); ++it) {
        if (it->second.rid == rid) {
            out.push_back(it->second);
        }
    }
    return out;
}

std::vector<Order> sorted_orders(Store &store) {
    std::vector<Order> out;
    for (std::map<int, Order>::iterator it = store.orders.begin(); it != store.orders.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}

int slot_load(Store &store, int rid, int slot, int skip_oid) {
    int load = 0;
    for (std::map<int, Order>::iterator it = store.orders.begin(); it != store.orders.end(); ++it) {
        const Order &order = it->second;
        if (order.id == skip_oid) {
            continue;
        }
        if (order.rid != rid || order.slot != slot) {
            continue;
        }
        if (order.status == "CANCELED") {
            continue;
        }
        load += 1;
    }
    return load;
}

void dish_revenue(Store &store, int rid, std::map<int, int> &units, std::map<int, int> &money) {
    for (std::map<int, Dish>::iterator it = store.dishes.begin(); it != store.dishes.end(); ++it) {
        if (it->second.rid == rid) {
            units[it->first] = 0;
            money[it->first] = 0;
        }
    }
    for (std::map<int, Order>::iterator it = store.orders.begin(); it != store.orders.end(); ++it) {
        const Order &order = it->second;
        if (order.rid != rid || order.status == "CANCELED") {
            continue;
        }
        for (size_t i = 0; i < order.lines.size(); i += 1) {
            int dish_id = order.lines[i].first;
            if (units.find(dish_id) == units.end()) {
                continue;
            }
            units[dish_id] += order.lines[i].second;
        }
    }
}

int order_units(const Order &order) {
    int total = 0;
    for (size_t i = 0; i < order.lines.size(); i += 1) {
        total += order.lines[i].second;
    }
    return total;
}

int custom_cents(const Order &order) {
    int cents = 0;
    for (size_t i = 0; i < order.customs.size(); i += 1) {
        int idx = custom_index(order.customs[i]);
        cents += CUSTOM_CENTS[idx];
    }
    return cents;
}

int custom_prep_sum(const Order &order) {
    int delta = 0;
    for (size_t i = 0; i < order.customs.size(); i += 1) {
        int idx = custom_index(order.customs[i]);
        delta += CUSTOM_PREP[idx];
    }
    return delta;
}

int order_subtotal(Store &store, const Order &order) {
    int base = 0;
    for (size_t i = 0; i < order.lines.size(); i += 1) {
        const Dish &dish = store.dishes[order.lines[i].first];
        base += dish.price * order.lines[i].second;
    }
    int value = base + custom_cents(order) * order_units(order);
    if (value < 0) {
        return 0;
    }
    return value;
}

int order_fee(Store &store, const Order &order) {
    if (order.mode == "PICKUP") {
        return 0;
    }
    return (order_subtotal(store, order) * FEE_NUM) / FEE_DEN;
}

int order_total(Store &store, const Order &order) {
    return order_subtotal(store, order) + order_fee(store, order);
}

int order_prep(Store &store, const Order &order) {
    int worst = 0;
    for (size_t i = 0; i < order.lines.size(); i += 1) {
        int prep = store.dishes[order.lines[i].first].prep;
        if (prep > worst) {
            worst = prep;
        }
    }
    int value = worst + custom_prep_sum(order);
    if (value < PREP_FLOOR) {
        return PREP_FLOOR;
    }
    return value;
}
