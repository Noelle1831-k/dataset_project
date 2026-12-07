#include "app.h"

static void copy_text(char *dst, const char *src) {
    size_t length = strlen(src);
    if (length > MAX_TOKEN) {
        length = MAX_TOKEN;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}

void store_init(Store *store) {
    store->count = 0;
    for (int i = 0; i < MAX_TERRITORIES; i += 1) {
        store->items[i].live = false;
    }
}

int store_size(const Store *store) {
    return store->count;
}

Territory *store_get(Store *store, const char *ident) {
    for (int i = 0; i < MAX_TERRITORIES; i += 1) {
        Territory *item = &store->items[i];
        if (item->live && strcmp(item->id, ident) == 0) {
            return item;
        }
    }
    return NULL;
}

bool store_has(const Store *store, const char *ident) {
    for (int i = 0; i < MAX_TERRITORIES; i += 1) {
        const Territory *item = &store->items[i];
        if (item->live && strcmp(item->id, ident) == 0) {
            return true;
        }
    }
    return false;
}

bool store_insert(Store *store, const Territory *territory) {
    if (store->count >= MAX_TERRITORIES) {
        return false;
    }
    for (int i = 0; i < MAX_TERRITORIES; i += 1) {
        Territory *slot = &store->items[i];
        if (!slot->live) {
            *slot = *territory;
            slot->live = true;
            store->count += 1;
            return true;
        }
    }
    return false;
}

bool store_erase(Store *store, const char *ident) {
    Territory *item = store_get(store, ident);
    if (item == NULL) {
        return false;
    }
    item->live = false;
    store->count -= 1;
    return true;
}

long long territory_attainment(const Territory *territory) {
    if (territory->quota == 0) {
        return 0;
    }
    return (territory->revenue * 10000LL) / territory->quota;
}

bool territory_assigned(const Territory *territory) {
    return strcmp(territory->rep, "UNASSIGNED") != 0;
}

void territory_touch(Territory *territory, long long revenue_delta, long long customer_delta) {
    territory->revenue += revenue_delta;
    territory->customers += customer_delta;
}

void territory_init(Territory *territory, const char *ident, const char *region,
                    const char *segment, const char *product, long long quota) {
    memset(territory, 0, sizeof(Territory));
    copy_text(territory->id, ident);
    copy_text(territory->region, region);
    copy_text(territory->segment, segment);
    copy_text(territory->product, product);
    copy_text(territory->rep, "UNASSIGNED");
    territory->quota = quota;
    territory->revenue = 0;
    territory->customers = 0;
    territory->live = true;
}
