#include "common.h"
static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}
int64_t met_percentile(const Strategy *items, int count, int64_t numerator, int64_t denominator) {
    int64_t rates[REG_MAX];
    int i;
    if (count <= 0 || denominator <= 0) return 0;
    for (i = 0; i < count; ++i) rates[i] = items[i].rate;
    qsort(rates, (size_t)count, sizeof(int64_t), cmp_i64);
    return rates[((int64_t)(count - 1) * numerator) / denominator];
}
void met_report(const Strategy *items, int count, char *out, size_t size) {
    int64_t rates[REG_MAX], total = 0, games = 0, wins = 0;
    int i;
    for (i = 0; i < count; ++i) {
        rates[i] = items[i].rate;
        games += items[i].games;
        wins += items[i].wins;
        total += items[i].rate;
    }
    qsort(rates, (size_t)count, sizeof(int64_t), cmp_i64);
    snprintf(out, size,
             "OK REPORT count=%d games=%" PRId64 " wins=%" PRId64 " avg=%" PRId64
             " median=%" PRId64 " best=%" PRId64 " worst=%" PRId64,
             count, games, wins, total / count, rates[(count - 1) / 2],
             rates[count - 1], rates[0]);
}
