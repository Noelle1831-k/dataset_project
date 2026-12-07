#include "app.h"

/* Integer budget reporting and descriptive statistics. */

void cmd_report(Store *store, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    char cats[MAX_ITEMS][CAT_LEN];
    int ncats = store_categories(store, cats, MAX_ITEMS);
    printf("REPORT %d\n", ncats);
    long long total_spent = 0;
    long long total_limit = 0;
    long long over_count = 0;
    int index = 0;
    while (index < ncats) {
        long long seen = 0;
        long long spent = store_category_total(store, cats[index], &seen);
        total_spent += spent;
        bool has_budget = false;
        long long limit = budget_get(store, cats[index], &has_budget);
        if (!has_budget) {
            printf("REPORT %s %lld - - - NONE\n", cats[index], spent);
            index += 1;
            continue;
        }
        total_limit += limit;
        long long remaining = limit - spent;
        long long pct = 0;
        if (limit > 0) {
            pct = (spent * 10000) / limit;
        }
        const char *state = "OK";
        if (spent > limit) {
            state = "OVER";
            over_count += 1;
        } else if (spent < limit) {
            state = "UNDER";
        }
        printf("REPORT %s %lld %lld %lld %lld %s\n",
               cats[index], spent, limit, remaining, pct, state);
        index += 1;
    }
    printf("TOTAL %lld %lld %lld\n", total_spent, total_limit, over_count);
}

void cmd_stats(Store *store, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long values[MAX_ITEMS];
    int nvalues = 0;
    int index = 0;
    while (index < store->count) {
        values[index] = store->items[index].amount;
        nvalues += 1;
        index += 1;
    }
    sort_amounts(values, nvalues);
    long long total = 0;
    index = 0;
    while (index < nvalues) {
        total += values[index];
        index += 1;
    }
    long long mean = 0;
    long long median = 0;
    if (nvalues > 0) {
        mean = total / (long long)nvalues;
        median = values[(nvalues - 1) / 2];
    }
    long long over_count = 0;
    int category_count = 0;
    char cats[MAX_ITEMS][CAT_LEN];
    int ncats = store_categories(store, cats, MAX_ITEMS);
    while (category_count < ncats) {
        bool has_budget = false;
        long long limit = budget_get(store, cats[category_count], &has_budget);
        long long seen = 0;
        long long spent = store_category_total(store, cats[category_count], &seen);
        if (has_budget && spent > limit) {
            over_count += 1;
        }
        category_count += 1;
    }
    int used = 0;
    index = 0;
    while (index < store->count) {
        bool seen_before = false;
        int probe = 0;
        while (probe < index) {
            if (strcmp(store->items[probe].cat, store->items[index].cat) == 0) {
                seen_before = true;
                break;
            }
            probe += 1;
        }
        if (!seen_before) {
            used += 1;
        }
        index += 1;
    }
    long long maximum = nvalues > 0 ? values[nvalues - 1] : 0;
    long long minimum = nvalues > 0 ? values[0] : 0;
    printf("STATS count=%d total=%lld mean=%lld median=%lld max=%lld min=%lld over=%lld cats=%d\n",
           nvalues, total, mean, median, maximum, minimum, over_count, used);
}
