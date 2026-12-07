#include "app.h"

static const int CATEGORY_ORDER[5] = {0, 1, 2, 4, 3};

static int cmp_cost(const void *left, const void *right) {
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

void cmd_stats(Store *store, History *hist, const Tokens *tokens) {
    (void)hist;
    if (tokens->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    int n = 0;
    long long seats = 0;
    long long booked = 0;
    long long total_cost = 0;
    long long rating_sum = 0;
    long long costs[MAX_EXP];
    for (int i = 0; i < store->exp_count; i += 1) {
        Experience *exp = &store->exps[i];
        if (!exp->active) {
            continue;
        }
        n += 1;
        seats += exp->seats;
        booked += exp->booked;
        total_cost += exp->cost;
        rating_sum += exp->rating;
        costs[n - 1] = exp->cost;
    }
    qsort(costs, (size_t)n, sizeof(long long), cmp_cost);
    long long median = 0;
    long long mean_cost = 0;
    long long avg_rating = 0;
    if (n > 0) {
        median = costs[(n - 1) / 2];
        mean_cost = total_cost / n;
        avg_rating = rating_sum / n;
    }
    long long util_bp = seats > 0 ? booked * 10000 / seats : 0;
    long long revenue = 0;
    long long cat_rev[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < store->book_count; i += 1) {
        Booking *book = &store->books[i];
        if (!book->active) {
            continue;
        }
        revenue += book->cost;
        Experience *exp = store_find(store, book->eid);
        if (exp != NULL) {
            int idx = category_index(exp->cat);
            if (idx >= 0) {
                cat_rev[idx] += book->cost;
            }
        }
    }
    const char *top = "none";
    long long best = 0;
    for (int i = 0; i < 5; i += 1) {
        int idx = CATEGORY_ORDER[i];
        if (cat_rev[idx] > best) {
            best = cat_rev[idx];
            top = CATEGORY_NAMES[idx];
        }
    }
    printf("STATS n=%d seats=%lld booked=%lld revenue=%lld mean_cost=%lld "
           "median_cost=%lld util_bp=%lld avg_rating=%lld top=%s\n",
           n, seats, booked, revenue, mean_cost, median, util_bp, avg_rating, top);
}
