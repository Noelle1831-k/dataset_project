#include "app.h"

void make_flow(Flow *out, int id, const char *src, const char *dst, int port, long long bytes, int flags) {
    out->id = id;
    out->port = port;
    out->bytes = bytes;
    out->flags = flags;
    out->src[0] = '\0';
    out->dst[0] = '\0';
    if (src != NULL) {
        snprintf(out->src, NAME_CAP, "%s", src);
    }
    if (dst != NULL) {
        snprintf(out->dst, NAME_CAP, "%s", dst);
    }
}

int volume_component(long long bytes) {
    long long volume = bytes / 4096;
    if (volume > 40) {
        volume = 40;
    }
    return (int)volume;
}

int risk_score(const Flow *flow) {
    int score = volume_component(flow->bytes);
    if (flow->flags & FLAG_AUTHFAIL) {
        score += 30;
    }
    if (flow->flags & FLAG_EXTERNAL) {
        score += 20;
    }
    if (flow->flags & FLAG_BULK) {
        score += 10;
    }
    if (flow->port <= 1023) {
        score += 10;
    }
    if (flow->flags & FLAG_INBOUND) {
        score += 5;
    }
    if (score > 100) {
        score = 100;
    }
    return score;
}

void risk_band(int score, char *out, size_t out_size) {
    const char *band = "LOW";
    if (score >= 70) {
        band = "CRITICAL";
    } else if (score >= 45) {
        band = "HIGH";
    } else if (score >= 20) {
        band = "MEDIUM";
    }
    snprintf(out, out_size, "%s", band);
}

void store_init(Store *store) {
    store->items = NULL;
    store->len = 0;
    store->cap = 0;
    store->order = 0;
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->len = 0;
    store->cap = 0;
}

int store_count(const Store *store) {
    return store->len;
}

int store_find(const Store *store, int id) {
    int low = 0;
    int high = store->len - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (store->items[mid].id == id) {
            return mid;
        }
        if (store->items[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

Flow *store_get(Store *store, int id) {
    int index = store_find(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

bool store_insert(Store *store, const Flow *flow) {
    if (store->len == store->cap) {
        int cap = store->cap == 0 ? 16 : store->cap * 2;
        Flow *grown = realloc(store->items, (size_t)cap * sizeof(Flow));
        if (grown == NULL) {
            return false;
        }
        store->items = grown;
        store->cap = cap;
    }
    int pos = store->len;
    while (pos > 0 && store->items[pos - 1].id > flow->id) {
        store->items[pos] = store->items[pos - 1];
        pos -= 1;
    }
    store->items[pos] = *flow;
    store->len += 1;
    store->order += 1;
    return true;
}

bool store_remove(Store *store, int id) {
    int index = store_find(store, id);
    if (index < 0) {
        return false;
    }
    int pos = index;
    while (pos + 1 < store->len) {
        store->items[pos] = store->items[pos + 1];
        pos += 1;
    }
    store->len -= 1;
    return true;
}
