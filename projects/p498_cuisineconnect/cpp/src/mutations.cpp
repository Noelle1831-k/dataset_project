// Create / customize / schedule / cancel state transitions with invariant checks.

#include "app.hpp"

static void resolve_lines(Store &store, int rid, const std::vector<std::pair<int, int> > &pairs,
                          std::vector<std::pair<int, int> > &lines) {
    if (pairs.empty()) {
        throw CommandError{"SYNTAX"};
    }
    if (static_cast<int>(pairs.size()) > MAX_LINES) {
        throw CommandError{"LIMIT"};
    }
    std::map<int, bool> seen;
    for (size_t i = 0; i < pairs.size(); i += 1) {
        int dish_id = pairs[i].first;
        if (seen.find(dish_id) != seen.end()) {
            throw CommandError{"DUP"};
        }
        seen[dish_id] = true;
        std::map<int, Dish>::iterator it = store.dishes.find(dish_id);
        if (it == store.dishes.end()) {
            throw CommandError{"NOTFOUND"};
        }
        if (it->second.rid != rid) {
            throw CommandError{"ARG"};
        }
        lines.push_back(pairs[i]);
    }
}

static void assert_capacity(Store &store, int rid, int slot, int skip_oid) {
    if (slot == -1) {
        return;
    }
    int capacity = store.restaurants[rid].capacity;
    int load = slot_load(store, rid, slot, skip_oid);
    if (load >= capacity) {
        throw CommandError{"CAPACITY"};
    }
}

void add_restaurant(Store &store, History &history, int rid, const std::string &name,
                    int capacity, int prep) {
    if (store.restaurants.find(rid) != store.restaurants.end()) {
        throw CommandError{"DUP"};
    }
    Restaurant restaurant;
    restaurant.id = rid;
    restaurant.name = name;
    restaurant.capacity = capacity;
    restaurant.prep = prep;
    store.restaurants[rid] = restaurant;
    history_push(history, "RESTAURANT", rid, NULL);
}

void add_dish(Store &store, History &history, int did, int rid, const std::string &name,
              int price, int prep, const std::string &diet) {
    if (store.dishes.find(did) != store.dishes.end()) {
        throw CommandError{"DUP"};
    }
    if (store.restaurants.find(rid) == store.restaurants.end()) {
        throw CommandError{"NOTFOUND"};
    }
    Dish dish;
    dish.id = did;
    dish.rid = rid;
    dish.name = name;
    dish.price = price;
    dish.prep = prep;
    dish.diet = diet;
    store.dishes[did] = dish;
    history_push(history, "DISH", did, NULL);
}

void add_order(Store &store, History &history, int oid, int rid, int slot,
               const std::string &mode, const std::vector<std::pair<int, int> > &pairs) {
    if (store.orders.find(oid) != store.orders.end()) {
        throw CommandError{"DUP"};
    }
    if (store.restaurants.find(rid) == store.restaurants.end()) {
        throw CommandError{"NOTFOUND"};
    }
    if (!valid_mode(mode)) {
        throw CommandError{"ARG"};
    }
    std::vector<std::pair<int, int> > lines;
    resolve_lines(store, rid, pairs, lines);
    assert_capacity(store, rid, slot, oid);
    Order order;
    order.id = oid;
    order.rid = rid;
    order.slot = slot;
    order.mode = mode;
    order.lines = lines;
    order.status = slot == -1 ? "NEW" : "SCHEDULED";
    store.orders[oid] = order;
    history_push(history, "ORDER", oid, NULL);
}

void apply_custom(Store &store, History &history, int oid, const std::string &code) {
    std::map<int, Order>::iterator it = store.orders.find(oid);
    if (it == store.orders.end()) {
        throw CommandError{"NOTFOUND"};
    }
    Order &order = it->second;
    if (order.status == "CANCELED") {
        throw CommandError{"STATE"};
    }
    if (custom_index(code) < 0) {
        throw CommandError{"ARG"};
    }
    for (size_t i = 0; i < order.customs.size(); i += 1) {
        if (order.customs[i] == code) {
            throw CommandError{"DUP"};
        }
    }
    if (static_cast<int>(order.customs.size()) >= MAX_CUSTOMS) {
        throw CommandError{"LIMIT"};
    }
    history_push(history, "CUSTOM", oid, &order);
    order.customs.push_back(code);
    if (order.status == "NEW") {
        order.status = "CUSTOMIZED";
    }
}

void schedule(Store &store, History &history, int oid, int slot) {
    std::map<int, Order>::iterator it = store.orders.find(oid);
    if (it == store.orders.end()) {
        throw CommandError{"NOTFOUND"};
    }
    Order &order = it->second;
    if (order.status == "CANCELED") {
        throw CommandError{"STATE"};
    }
    assert_capacity(store, order.rid, slot, oid);
    history_push(history, "SCHEDULE", oid, &order);
    order.slot = slot;
    if (slot == -1) {
        if (order.status == "SCHEDULED") {
            order.status = "NEW";
        }
    } else {
        order.status = "SCHEDULED";
    }
}

void cancel(Store &store, History &history, int oid) {
    std::map<int, Order>::iterator it = store.orders.find(oid);
    if (it == store.orders.end()) {
        throw CommandError{"NOTFOUND"};
    }
    Order &order = it->second;
    if (order.status == "CANCELED") {
        throw CommandError{"STATE"};
    }
    history_push(history, "DEL", oid, &order);
    order.status = "CANCELED";
}
