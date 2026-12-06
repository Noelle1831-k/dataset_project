#include "app.hpp"

Store::Store() : orders_placed(0), orders_cancelled(0) {}

Restaurant *Store::restaurant(const std::string &rid) {
    for (auto &item : restaurants) {
        if (item.rid == rid) {
            return &item;
        }
    }
    return nullptr;
}

Dish *Store::dish(const std::string &did) {
    for (auto &item : dishes) {
        if (item.did == did) {
            return &item;
        }
    }
    return nullptr;
}

User *Store::user(const std::string &uid) {
    for (auto &item : users) {
        if (item.uid == uid) {
            return &item;
        }
    }
    return nullptr;
}

Order *Store::order(const std::string &oid) {
    for (auto &item : orders) {
        if (item.oid == oid) {
            return &item;
        }
    }
    return nullptr;
}

int Store::active_at(const std::string &rid) {
    int count = 0;
    for (const auto &item : orders) {
        if (item.rid == rid) {
            count += 1;
        }
    }
    return count;
}

std::vector<Order> Store::orders_of_dish(const std::string &did) {
    std::vector<Order> hits;
    for (const auto &item : orders) {
        if (item.did == did) {
            hits.push_back(item);
        }
    }
    return hits;
}

std::vector<Order> Store::orders_of_user(const std::string &uid) {
    std::vector<Order> hits;
    for (const auto &item : orders) {
        if (item.uid == uid) {
            hits.push_back(item);
        }
    }
    return hits;
}

bool Store::drop_order(const std::string &oid) {
    for (auto it = orders.begin(); it != orders.end(); ++it) {
        if (it->oid == oid) {
            orders.erase(it);
            return true;
        }
    }
    return false;
}

int Store::totals() {
    int revenue = 0;
    for (const auto &item : orders) {
        revenue += item.total;
    }
    return revenue;
}
