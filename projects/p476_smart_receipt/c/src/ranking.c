#include "app.h"

int select_top(const Store *store, long long k, const char *category,
               long long date_lo, long long date_hi, Receipt *out) {
    Receipt found[CAPACITY];
    int count = scan(store, category, date_lo, date_hi, 0, MAX_AMOUNT, found);
    qsort(found, (size_t)count, sizeof(Receipt), compare_ranked);
    if (k > (long long)count) {
        k = (long long)count;
    }
    for (long long i = 0; i < k; i++) {
        out[i] = found[i];
    }
    return (int)k;
}

void handle_top(Store *store, char **args, int argc) {
    char category[MAX_CAT_LEN + 1];
    long long k = 0;
    long long date_lo = 0;
    long long date_hi = 0;
    if (argc != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(args[0], 1, RANK_LIMIT, &k)) {
        printf("ERR LIMIT\n");
        return;
    }
    if (!parse_category(args[1], true, category)) {
        printf("ERR NAME\n");
        return;
    }
    if (!parse_date(args[2], &date_lo)) {
        printf("ERR DATE\n");
        return;
    }
    if (!parse_date(args[3], &date_hi)) {
        printf("ERR DATE\n");
        return;
    }
    if (date_lo > date_hi) {
        printf("ERR RANGE\n");
        return;
    }
    Receipt chosen[RANK_LIMIT];
    int count = select_top(store, k, category, date_lo, date_hi, chosen);
    printf("TOP %d\n", count);
    for (int i = 0; i < count; i++) {
        char line[128];
        project(&chosen[i], line);
        printf("%s\n", line);
    }
}
