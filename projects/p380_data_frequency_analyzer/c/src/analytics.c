#include "app.h"

long long scaled_cents(long long num, long long den) {
    bool negative = num < 0;
    long long amount = (negative ? -num : num) * 100 / den;
    if (negative) {
        return -amount;
    }
    return amount;
}

void format_cents(long long cents, char *out, size_t size) {
    const char *sign = cents < 0 ? "-" : "";
    long long value = cents < 0 ? -cents : cents;
    snprintf(out, size, "%s%lld.%02d", sign, value / 100, (int)(value % 100));
}

void print_stats(const Dataset *ds, const char *name) {
    int n = ds->len;
    long long *values = (long long *)malloc(sizeof(long long) * (size_t)n);
    if (values == NULL) {
        return;
    }
    memcpy(values, ds->values, sizeof(long long) * (size_t)n);
    int i = 1;
    while (i < n) {
        long long key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
        i += 1;
    }
    long long total = 0;
    i = 0;
    while (i < n) {
        total += values[i];
        i += 1;
    }
    long long mean_cents = scaled_cents(total, n);
    long long median_cents = 0;
    if (n % 2 == 1) {
        median_cents = values[n / 2] * 100;
    } else {
        median_cents = scaled_cents(values[n / 2 - 1] + values[n / 2], 2);
    }
    FreqRow *table = NULL;
    int distinct = 0;
    long long matched = 0;
    freq_table(ds, false, 0, false, 0, &table, &distinct, &matched);
    long long mode = table[0].value;
    int mode_count = 0;
    i = 0;
    while (i < distinct) {
        if (table[i].count > mode_count) {
            mode = table[i].value;
            mode_count = table[i].count;
        }
        i += 1;
    }
    char mean[32];
    char median[32];
    format_cents(mean_cents, mean, sizeof(mean));
    format_cents(median_cents, median, sizeof(median));
    printf("STATS %s n=%d distinct=%d min=%lld max=%lld sum=%lld mean=%s median=%s mode=%lld mode_count=%d\n",
           name, n, distinct, values[0], values[n - 1], total, mean, median, mode, mode_count);
    free(table);
    free(values);
}
