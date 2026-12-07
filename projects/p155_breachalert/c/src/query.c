#include "app.h"

static void print_row(const Item *item) {
    printf("ROW %d %d %d %s %s\n", item->iid, item->sev, item->risk,
           item->asset, item->state);
}

static int risk_order(const void *left, const void *right) {
    const Item *a = (const Item *)left;
    const Item *b = (const Item *)right;
    if (a->risk != b->risk) {
        return a->risk < b->risk ? 1 : -1;
    }
    if (a->iid != b->iid) {
        return a->iid < b->iid ? -1 : 1;
    }
    return 0;
}

void cmd_query(const Store *store, const char *state, int min_risk) {
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Item *item = &store->items[i];
        if (strcmp(state, "*") != 0 && strcmp(item->state, state) != 0) {
            continue;
        }
        if (item->risk < min_risk) {
            continue;
        }
        total += 1;
    }
    printf("OK %d\n", total);
    for (int i = 0; i < store->count; i += 1) {
        const Item *item = &store->items[i];
        if (strcmp(state, "*") != 0 && strcmp(item->state, state) != 0) {
            continue;
        }
        if (item->risk < min_risk) {
            continue;
        }
        print_row(item);
    }
}

void cmd_scan(const Store *store, const char *prefix, int min_risk) {
    Item rows[STORE_CAPACITY];
    int total = 0;
    size_t plen = strlen(prefix);
    for (int i = 0; i < store->count; i += 1) {
        const Item *item = &store->items[i];
        if (strncmp(item->asset, prefix, plen) != 0) {
            continue;
        }
        if (item->risk < min_risk) {
            continue;
        }
        rows[total] = *item;
        total += 1;
    }
    qsort(rows, (size_t)total, sizeof(Item), risk_order);
    printf("OK %d\n", total);
    for (int i = 0; i < total; i += 1) {
        print_row(&rows[i]);
    }
}

void cmd_alerts(const Store *store) {
    Item rows[STORE_CAPACITY];
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Item *item = &store->items[i];
        if (strcmp(item->state, "OPEN") != 0) {
            continue;
        }
        if (item->risk < ALERT_RISK) {
            continue;
        }
        rows[total] = *item;
        total += 1;
    }
    qsort(rows, (size_t)total, sizeof(Item), risk_order);
    printf("OK %d\n", total);
    for (int i = 0; i < total; i += 1) {
        printf("ALERT %d %d %s\n", rows[i].iid, rows[i].risk, rows[i].asset);
    }
}
