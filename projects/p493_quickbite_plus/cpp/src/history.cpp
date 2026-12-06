#include "app.hpp"

History::History() {}

void History::record(const std::string &kind, const std::string &id, const Order *payload) {
    JournalEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.has_payload = payload != nullptr;
    if (payload != nullptr) {
        entry.payload = *payload;
    }
    entries.push_back(entry);
}

int History::size() {
    return static_cast<int>(entries.size());
}

std::string History::undo(Store &store, std::string &line) {
    if (entries.empty()) {
        return "EMPTY_HISTORY";
    }
    JournalEntry entry = entries.back();
    if (entry.kind == "RESTAURANT") {
        for (const auto &dish : store.dishes) {
            if (dish.rid == entry.id) {
                return "UNDO_BLOCKED";
            }
        }
        Restaurant *house = store.restaurant(entry.id);
        if (house == nullptr) {
            return "UNDO_BLOCKED";
        }
        for (auto it = store.restaurants.begin(); it != store.restaurants.end(); ++it) {
            if (it->rid == entry.id) {
                store.restaurants.erase(it);
                break;
            }
        }
    } else if (entry.kind == "DISH") {
        if (!store.orders_of_dish(entry.id).empty()) {
            return "UNDO_BLOCKED";
        }
        Dish *item = store.dish(entry.id);
        if (item == nullptr) {
            return "UNDO_BLOCKED";
        }
        for (auto it = store.dishes.begin(); it != store.dishes.end(); ++it) {
            if (it->did == entry.id) {
                store.dishes.erase(it);
                break;
            }
        }
    } else if (entry.kind == "USER") {
        if (!store.orders_of_user(entry.id).empty()) {
            return "UNDO_BLOCKED";
        }
        User *guest = store.user(entry.id);
        if (guest == nullptr) {
            return "UNDO_BLOCKED";
        }
        for (auto it = store.users.begin(); it != store.users.end(); ++it) {
            if (it->uid == entry.id) {
                store.users.erase(it);
                break;
            }
        }
    } else if (entry.kind == "ORDER") {
        if (store.order(entry.id) == nullptr) {
            return "UNDO_BLOCKED";
        }
        store.drop_order(entry.id);
    } else if (entry.kind == "CANCEL") {
        if (!entry.has_payload) {
            return "UNDO_BLOCKED";
        }
        Restaurant *house = store.restaurant(entry.payload.rid);
        if (house != nullptr && store.active_at(entry.payload.rid) >= house->capacity) {
            return "UNDO_BLOCKED";
        }
        store.orders.push_back(entry.payload);
    } else {
        return "UNDO_BLOCKED";
    }
    entries.pop_back();
    line = "OK UNDO " + entry.kind + " " + entry.id;
    return "";
}
