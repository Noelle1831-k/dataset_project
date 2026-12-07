#include "app.h"

long long item_total(const Item *item) {
    return (long long)item->qty * (long long)item->value;
}

const char *item_status(const Item *item) {
    if (item->expires > 0) {
        return "ACTIVE";
    }
    return "EXPIRED";
}

void store_init(Store *store) {
    store->count = 0;
    store->revision = 0;
}

int store_find(const Store *store, int item_id) {
    int lo = 0;
    int hi = store->count - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (store->items[mid].id == item_id) {
            return mid;
        }
        if (store->items[mid].id < item_id) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

int store_has(const Store *store, int item_id) {
    return store_find(store, item_id) >= 0;
}

Item *store_get(Store *store, int item_id) {
    int pos = store_find(store, item_id);
    if (pos < 0) {
        return NULL;
    }
    return &store->items[pos];
}

int store_put(Store *store, const Item *item) {
    int pos = 0;
    if (store->count >= MAX_ITEMS) {
        return 0;
    }
    while (pos < store->count && store->items[pos].id < item->id) {
        pos += 1;
    }
    if (pos < store->count) {
        memmove(&store->items[pos + 1], &store->items[pos],
                (size_t)(store->count - pos) * sizeof(Item));
    }
    store->items[pos] = *item;
    store->count += 1;
    store->revision += 1;
    return 1;
}

int store_drop(Store *store, int item_id) {
    int pos = store_find(store, item_id);
    if (pos < 0) {
        return 0;
    }
    if (pos + 1 < store->count) {
        memmove(&store->items[pos], &store->items[pos + 1],
                (size_t)(store->count - pos - 1) * sizeof(Item));
    }
    store->count -= 1;
    store->revision += 1;
    return 1;
}

int store_at_capacity(const Store *store) {
    return store->count >= MAX_ITEMS;
}

long long store_total_value(const Store *store) {
    long long acc = 0;
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        acc += item_total(&store->items[i]);
    }
    return acc;
}

long long store_total_qty(const Store *store) {
    long long acc = 0;
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        acc += (long long)store->items[i].qty;
    }
    return acc;
}

int store_count_expired(const Store *store) {
    int n = 0;
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].expires == 0) {
            n += 1;
        }
    }
    return n;
}

void out_reset(OutBuf *buf) {
    buf->count = 0;
    buf->overflow = 0;
}

void out_add(OutBuf *buf, const char *text) {
    if (buf->count >= OUT_CAP) {
        buf->overflow = 1;
        return;
    }
    snprintf(buf->lines[buf->count], LINE_LEN, "%s", text);
    buf->count += 1;
}

void out_add1(OutBuf *buf, const char *fmt, long long a) {
    char scratch[LINE_LEN];
    snprintf(scratch, LINE_LEN, fmt, a);
    out_add(buf, scratch);
}

void out_addf(OutBuf *buf, const char *fmt, long long a, long long b) {
    char scratch[LINE_LEN];
    snprintf(scratch, LINE_LEN, fmt, a, b);
    out_add(buf, scratch);
}

void out_flush(const OutBuf *buf) {
    int i = 0;
    for (i = 0; i < buf->count; i += 1) {
        printf("%s\n", buf->lines[i]);
    }
}
