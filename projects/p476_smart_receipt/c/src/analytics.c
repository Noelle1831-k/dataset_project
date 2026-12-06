#include "app.h"

static int compare_amount(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

long long median_of(const long long *values, int n) {
    if (n <= 0) {
        return 0;
    }
    int mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    long long pair = values[mid - 1] + values[mid];
    return pair / 2;
}

void summarize(const Receipt *items, int n, long long *stats) {
    long long values[CAPACITY];
    for (int i = 0; i < n; i++) {
        values[i] = items[i].amount;
    }
    qsort(values, (size_t)n, sizeof(long long), compare_amount);
    for (int i = 0; i < 6; i++) {
        stats[i] = 0;
    }
    if (n == 0) {
        return;
    }
    long long total = 0;
    for (int i = 0; i < n; i++) {
        total += values[i];
    }
    stats[0] = n;
    stats[1] = total;
    stats[2] = total / n;
    stats[3] = median_of(values, n);
    stats[4] = values[0];
    stats[5] = values[n - 1];
}

void handle_stat(Store *store, char **args, int argc) {
    char category[MAX_CAT_LEN + 1];
    long long date_lo = 0;
    long long date_hi = 0;
    if (argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_category(args[0], true, category)) {
        printf("ERR NAME\n");
        return;
    }
    if (!parse_date(args[1], &date_lo)) {
        printf("ERR DATE\n");
        return;
    }
    if (!parse_date(args[2], &date_hi)) {
        printf("ERR DATE\n");
        return;
    }
    if (date_lo > date_hi) {
        printf("ERR RANGE\n");
        return;
    }
    Receipt items[CAPACITY];
    int count = scan(store, category, date_lo, date_hi, 0, MAX_AMOUNT, items);
    long long stats[6];
    summarize(items, count, stats);
    printf("STAT %lld %lld %lld %lld %lld %lld\n", stats[0], stats[1],
           stats[2], stats[3], stats[4], stats[5]);
}
