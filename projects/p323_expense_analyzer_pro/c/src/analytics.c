#include "app.h"

#include <stddef.h>

long long median_amount(const Store *store) {
    long long amounts[MAX_ITEMS];
    int count = 0;
    int index = 0;
    long long scratch = 0;
    while (index < store->item_count) {
        int position = count;
        amounts[count] = store->items[index].amount;
        count += 1;
        while (position > 0 && amounts[position - 1] > amounts[position]) {
            scratch = amounts[position - 1];
            amounts[position - 1] = amounts[position];
            amounts[position] = scratch;
            position -= 1;
        }
        index += 1;
    }
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return amounts[count / 2];
    }
    return (amounts[count / 2 - 1] + amounts[count / 2]) / 2;
}

int distinct_dates(const Store *store) {
    int count = 0;
    int index = 0;
    while (index < store->item_count) {
        int probe = 0;
        bool seen = false;
        while (probe < index) {
            if (store->items[probe].date == store->items[index].date) {
                seen = true;
                break;
            }
            probe += 1;
        }
        if (!seen) {
            count += 1;
        }
        index += 1;
    }
    return count;
}

const char *budget_status(const Store *store, const char *category, long long total) {
    long long limit = 0;
    if (!store_has_budget(store, category)) {
        return "UNSET";
    }
    limit = store_budget_of(store, category);
    if (total > limit) {
        return "OVER";
    }
    if (total == limit) {
        return "EXACT";
    }
    return "UNDER";
}

void top_category(const Store *store, char *cat_out, long long *total_out) {
    CatTotal totals[CATEGORY_MAX];
    int count = spend_by_category(store, totals, CATEGORY_MAX);
    int index = 0;
    bool found = false;
    long long best_total = 0;
    snprintf(cat_out, NAME_SIZE, "%s", "-");
    *total_out = 0;
    while (index < count) {
        bool better = !found || totals[index].total > best_total;
        if (!better && found && totals[index].total == best_total) {
            if (strcmp(totals[index].cat, cat_out) < 0) {
                better = true;
            }
        }
        if (better) {
            snprintf(cat_out, NAME_SIZE, "%s", totals[index].cat);
            best_total = totals[index].total;
            found = true;
        }
        index += 1;
    }
    if (found) {
        *total_out = best_total;
    }
}

long long mean_amount(const Store *store, long long grand) {
    int size = store_count(store);
    if (size == 0) {
        return 0;
    }
    return grand / (long long)size;
}

void cmd_report(const Store *store) {
    char names[CATEGORY_MAX][NAME_SIZE];
    CatTotal totals[CATEGORY_MAX];
    int name_count = 0;
    int total_count = 0;
    int index = 0;
    long long grand = 0;
    long long projected = 0;
    long long best_total = 0;
    long long median = 0;
    char best_cat[NAME_SIZE];
    int dates = 0;
    total_count = spend_by_category(store, totals, CATEGORY_MAX);
    while (index < total_count) {
        grand += totals[index].total;
        index += 1;
    }
    name_count = store_category_names(store, names, CATEGORY_MAX);
    printf("REPORT %d %lld\n", name_count, grand);
    index = 0;
    while (index < name_count) {
        long long total = 0;
        long long limit = store_budget_of(store, names[index]);
        long long variance = 0;
        int probe = 0;
        while (probe < total_count) {
            if (strcmp(totals[probe].cat, names[index]) == 0) {
                total = totals[probe].total;
                break;
            }
            probe += 1;
        }
        variance = limit - total;
        printf("C %s %lld %lld %lld %s\n", names[index], total, limit, variance,
               budget_status(store, names[index], total));
        index += 1;
    }
    median = median_amount(store);
    printf("MEAN %d %lld\n", store_count(store), mean_amount(store, grand));
    printf("MEDIAN %lld\n", median);
    top_category(store, best_cat, &best_total);
    printf("TOP %s %lld\n", best_cat, best_total);
    dates = distinct_dates(store);
    if (dates > 0) {
        projected = grand * 30 / (long long)dates;
    }
    printf("FORECAST %lld\n", projected);
}
