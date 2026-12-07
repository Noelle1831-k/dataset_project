#include "app.h"

void init_store(Store *store) {
    store->count = 0;
    store->order = 0;
}

Item *find_item(Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, id) == 0) {
            return &store->items[index];
        }
        index++;
    }
    return NULL;
}

Item *add_item(Store *store, const char *id, ll modules, ll loc, ll complexity, ll team) {
    if (store->count >= MAX_ITEMS || find_item(store, id) != NULL) {
        return NULL;
    }
    Item *slot = &store->items[store->count];
    strncpy(slot->id, id, ID_LENGTH);
    slot->id[ID_LENGTH] = '\0';
    slot->modules = modules;
    slot->loc = loc;
    slot->complexity = complexity;
    slot->team = team;
    store->count++;
    store->order++;
    return slot;
}

Item *restore_item(Store *store, const Item *snapshot) {
    if (store->count >= MAX_ITEMS || find_item(store, snapshot->id) != NULL) {
        return NULL;
    }
    Item *slot = &store->items[store->count];
    *slot = *snapshot;
    store->count++;
    store->order++;
    return slot;
}

int remove_item(Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, id) == 0) {
            int next = index;
            while (next + 1 < store->count) {
                store->items[next] = store->items[next + 1];
                next++;
            }
            store->count--;
            return 1;
        }
        index++;
    }
    return 0;
}

ll field_value(const Item *item, int index) {
    if (index == 0) {
        return item->modules;
    }
    if (index == 1) {
        return item->loc;
    }
    if (index == 2) {
        return item->complexity;
    }
    if (index == 3) {
        return item->team;
    }
    return -1;
}

void set_field(Item *item, int index, ll value) {
    if (index == 0) {
        item->modules = value;
    } else if (index == 1) {
        item->loc = value;
    } else if (index == 2) {
        item->complexity = value;
    } else if (index == 3) {
        item->team = value;
    }
}
