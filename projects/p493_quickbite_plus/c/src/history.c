#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record(History *history, const char *kind, const char *id, const Order *payload) {
    if (history->count >= MAX_ITEMS) {
        return;
    }
    JournalEntry *entry = &history->entries[history->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->id, sizeof(entry->id), "%s", id);
    if (payload != NULL) {
        entry->has_payload = 1;
        entry->payload = *payload;
    }
    history->count += 1;
}

int history_size(History *history) {
    return history->count;
}

const char *history_undo(History *history, Store *store, char *line, size_t cap) {
    if (history->count == 0) {
        return "EMPTY_HISTORY";
    }
    JournalEntry *entry = &history->entries[history->count - 1];
    if (strcmp(entry->kind, "RESTAURANT") == 0) {
        for (int index = 0; index < store->dish_count; index += 1) {
            if (strcmp(store->dishes[index].rid, entry->id) == 0) {
                return "UNDO_BLOCKED";
            }
        }
        Restaurant *house = store_restaurant(store, entry->id);
        if (house == NULL) {
            return "UNDO_BLOCKED";
        }
        int at = (int)(house - store->restaurants);
        for (int scan = at; scan + 1 < store->restaurant_count; scan += 1) {
            store->restaurants[scan] = store->restaurants[scan + 1];
        }
        store->restaurant_count -= 1;
    } else if (strcmp(entry->kind, "DISH") == 0) {
        if (store_orders_of_dish(store, entry->id) > 0) {
            return "UNDO_BLOCKED";
        }
        Dish *item = store_dish(store, entry->id);
        if (item == NULL) {
            return "UNDO_BLOCKED";
        }
        int at = (int)(item - store->dishes);
        for (int scan = at; scan + 1 < store->dish_count; scan += 1) {
            store->dishes[scan] = store->dishes[scan + 1];
        }
        store->dish_count -= 1;
    } else if (strcmp(entry->kind, "USER") == 0) {
        if (store_orders_of_user(store, entry->id) > 0) {
            return "UNDO_BLOCKED";
        }
        User *guest = store_user(store, entry->id);
        if (guest == NULL) {
            return "UNDO_BLOCKED";
        }
        int at = (int)(guest - store->users);
        for (int scan = at; scan + 1 < store->user_count; scan += 1) {
            store->users[scan] = store->users[scan + 1];
        }
        store->user_count -= 1;
    } else if (strcmp(entry->kind, "ORDER") == 0) {
        if (store_order(store, entry->id) == NULL) {
            return "UNDO_BLOCKED";
        }
        store_drop_order(store, entry->id);
    } else if (strcmp(entry->kind, "CANCEL") == 0) {
        if (!entry->has_payload) {
            return "UNDO_BLOCKED";
        }
        Restaurant *house = store_restaurant(store, entry->payload.rid);
        if (house != NULL && store_active_at(store, entry->payload.rid) >= house->capacity) {
            return "UNDO_BLOCKED";
        }
        if (store->order_count >= MAX_ITEMS) {
            return "UNDO_BLOCKED";
        }
        store->orders[store->order_count] = entry->payload;
        store->order_count += 1;
    } else {
        return "UNDO_BLOCKED";
    }
    snprintf(line, cap, "OK UNDO %s %s", entry->kind, entry->id);
    history->count -= 1;
    return NULL;
}
