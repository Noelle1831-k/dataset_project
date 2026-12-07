/* Aggregate statistics: totals, integer mean/median and peak slot detection. */

#include "app.h"

int median_of(int *values, int count) {
    int ordered[MAX_ORDER];
    int i = 0;
    int mid = 0;
    if (count <= 0) {
        return 0;
    }
    while (i < count) {
        int value = values[i];
        int pos = i;
        int j = 0;
        while (j < i) {
            if (value < ordered[j]) {
                pos = j;
                break;
            }
            j += 1;
        }
        j = i;
        while (j > pos) {
            ordered[j] = ordered[j - 1];
            j -= 1;
        }
        ordered[pos] = value;
        i += 1;
    }
    mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

void peak_slot(Order **orders, int count, int *slot_out, int *count_out) {
    int counts[96];
    int i = 0;
    int best_slot = -1;
    int best_count = 0;
    int s = 0;
    while (s < 96) {
        counts[s] = 0;
        s += 1;
    }
    while (i < count) {
        Order *order = orders[i];
        i += 1;
        if (strcmp(order->status, "CANCELED") == 0) {
            continue;
        }
        if (order->slot < 0 || order->slot > 1425) {
            continue;
        }
        counts[order->slot / 15] += 1;
    }
    s = 0;
    while (s < 96) {
        if (counts[s] > best_count) {
            best_count = counts[s];
            best_slot = s * 15;
        }
        s += 1;
    }
    *slot_out = best_slot;
    *count_out = best_count;
}

void stats_report(Store *store, int rid, int scoped) {
    Order *active[MAX_ORDER];
    int totals[MAX_ORDER];
    int nactive = 0;
    int norders = 0;
    int revenue = 0;
    int units = 0;
    int mean = 0;
    int median = 0;
    int peak = -1;
    int peakcount = 0;
    int i = 0;
    if (scoped && find_restaurant(store, rid) == NULL) {
        err_set("NOTFOUND");
        return;
    }
    while (i < store->norder) {
        Order *order = &store->orders[i];
        i += 1;
        if (scoped && order->rid != rid) {
            continue;
        }
        norders += 1;
        if (strcmp(order->status, "CANCELED") == 0) {
            continue;
        }
        active[nactive] = order;
        totals[nactive] = order_total(store, order);
        nactive += 1;
        revenue += totals[nactive - 1];
        units += order_units(order);
    }
    if (nactive > 0) {
        mean = revenue / nactive;
    }
    median = median_of(totals, nactive);
    peak_slot(active, nactive, &peak, &peakcount);
    if (scoped) {
        printf("OK STATS %d", rid);
    } else {
        printf("OK STATS ALL");
    }
    printf(" orders=%d active=%d units=%d revenue=%d avg=%d median=%d peak=",
           norders, nactive, units, revenue, mean, median);
    if (peak >= 0) {
        printf("%d", peak);
    } else {
        printf("-");
    }
    printf(" peakcount=%d\n", peakcount);
}
