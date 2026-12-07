#include "app.h"

static int query_find_index(const Store *store, const char *name) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int query_value(const Store *store, const char *name, long long *value) {
    int index = query_find_index(store, name);
    if (index < 0) {
        return 0;
    }
    *value = store->items[index].value;
    return 1;
}

int query_count(const Store *store) {
    return store->count;
}

void cmd_get(const Store *store, const char *name, char *out, size_t out_cap) {
    long long value = 0;
    if (!query_value(store, name, &value)) {
        snprintf(out, out_cap, "ERR UNKNOWN");
        return;
    }
    snprintf(out, out_cap, "VALUE %s %lld", name, value);
}
