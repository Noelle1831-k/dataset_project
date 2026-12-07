#include "app.h"

int filter_by_limit(const Store *store, ll max_total, RankRow *rows, int cap) {
    int count = 0;
    int index = 0;
    while (index < store->count) {
        Metrics metric;
        metrics_for(&store->items[index], &metric);
        if (metric.elapsed <= max_total && count < cap) {
            strncpy(rows[count].id, store->items[index].id, ID_LENGTH);
            rows[count].id[ID_LENGTH] = '\0';
            rows[count].elapsed = metric.elapsed;
            count++;
        }
        index++;
    }
    return count;
}

ll count_above(const Store *store, ll max_total) {
    ll total = 0;
    int index = 0;
    while (index < store->count) {
        Metrics metric;
        metrics_for(&store->items[index], &metric);
        if (metric.elapsed > max_total) {
            total++;
        }
        index++;
    }
    return total;
}

int ids_in_band(const Store *store, ll low, ll high, char *out, int cap) {
    int count = 0;
    int used = 0;
    int index = 0;
    out[0] = '\0';
    while (index < store->count) {
        Metrics metric;
        metrics_for(&store->items[index], &metric);
        index++;
        if (metric.elapsed < low || metric.elapsed > high) {
            continue;
        }
        const char *separator = count == 0 ? "" : " ";
        int room = cap - used;
        if (room <= 0) {
            break;
        }
        used += snprintf(out + used, (size_t)room, "%s%s", separator,
                         store->items[index - 1].id);
        count++;
    }
    return count;
}
