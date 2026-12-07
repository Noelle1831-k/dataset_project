#include "app.h"

static int int_order(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void cmd_stats(const Store *store) {
    int n = store_count(store);
    if (n == 0) {
        printf("OK 0 0 0 0 0 0 0 0\n");
        return;
    }
    long long total = 0;
    int max_risk = 0;
    int open_count = 0;
    int triaged_count = 0;
    int closed_count = 0;
    int risks[STORE_CAPACITY];
    for (int i = 0; i < n; i += 1) {
        const Item *item = &store->items[i];
        total += item->risk;
        risks[i] = item->risk;
        if (item->risk > max_risk) {
            max_risk = item->risk;
        }
        if (strcmp(item->state, "OPEN") == 0) {
            open_count += 1;
        } else if (strcmp(item->state, "TRIAGED") == 0) {
            triaged_count += 1;
        } else if (strcmp(item->state, "CLOSED") == 0) {
            closed_count += 1;
        }
    }
    qsort(risks, (size_t)n, sizeof(int), int_order);
    int median = 0;
    if (n % 2 == 1) {
        median = risks[n / 2];
    } else {
        median = (risks[n / 2 - 1] + risks[n / 2]) / 2;
    }
    long long mean = total / n;
    printf("OK %d %lld %lld %d %d %d %d %d\n", n, total, mean, median, max_risk,
           open_count, triaged_count, closed_count);
}
