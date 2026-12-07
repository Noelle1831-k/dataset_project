#include "app.h"

typedef struct RegionTotal {
    char region[MAX_TOKEN + 1];
    long long revenue;
} RegionTotal;

static int value_order(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static long long median_lower(long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(long long), value_order);
    return values[(count - 1) / 2];
}

static void best_region(Store *store, char *out, size_t cap) {
    RegionTotal totals[MAX_TERRITORIES];
    int total_count = 0;
    for (int i = 0; i < MAX_TERRITORIES; i += 1) {
        Territory *item = &store->items[i];
        if (!item->live) {
            continue;
        }
        int found = -1;
        for (int j = 0; j < total_count; j += 1) {
            if (strcmp(totals[j].region, item->region) == 0) {
                found = j;
                break;
            }
        }
        if (found < 0) {
            found = total_count;
            snprintf(totals[found].region, sizeof(totals[found].region), "%s", item->region);
            totals[found].revenue = 0;
            total_count += 1;
        }
        totals[found].revenue += item->revenue;
    }
    long long best = -1;
    snprintf(out, cap, "NONE");
    for (int i = 0; i < total_count; i += 1) {
        if (totals[i].revenue > best ||
            (totals[i].revenue == best && strcmp(totals[i].region, out) < 0)) {
            best = totals[i].revenue;
            snprintf(out, cap, "%s", totals[i].region);
        }
    }
}

int stats_lines(Store *store) {
    long long count = 0;
    long long revenue = 0;
    long long customers = 0;
    long long quota = 0;
    long long assigned = 0;
    long long values[MAX_TERRITORIES];
    int value_count = 0;
    for (int i = 0; i < MAX_TERRITORIES; i += 1) {
        Territory *item = &store->items[i];
        if (!item->live) {
            continue;
        }
        count += 1;
        revenue += item->revenue;
        customers += item->customers;
        quota += item->quota;
        values[value_count] = item->revenue;
        value_count += 1;
        if (territory_assigned(item)) {
            assigned += 1;
        }
    }
    long long attainment = quota == 0 ? 0 : (revenue * 10000LL) / quota;
    long long mean_rev = count == 0 ? 0 : revenue / count;
    char top[MAX_TOKEN + 1];
    best_region(store, top, sizeof(top));
    printf("COUNT %lld\n", count);
    printf("REVENUE %lld\n", revenue);
    printf("CUSTOMERS %lld\n", customers);
    printf("QUOTA %lld\n", quota);
    printf("ATTAINMENT %lld\n", attainment);
    printf("MEAN_REV %lld\n", mean_rev);
    printf("MEDIAN_REV %lld\n", median_lower(values, value_count));
    printf("TOP_REGION %s\n", top);
    printf("ASSIGNED %lld\n", assigned);
    printf("UNASSIGNED %lld\n", count - assigned);
    return ERR_NONE;
}
