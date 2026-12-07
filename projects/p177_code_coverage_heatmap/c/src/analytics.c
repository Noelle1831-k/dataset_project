#include "app.h"

static int compare_value(const void *left, const void *right) {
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

void handle_stats(Store *store, char tokens[MAX_TOKENS][TOKEN_MAX], int argc) {
    if (!expect_args(argc, 0, 1)) {
        printf("ERR SYNTAX\n");
        return;
    }
    char module[TOKEN_MAX];
    if (!parse_module(tokens, argc, 0, module)) {
        printf("ERR ARG\n");
        return;
    }
    static Record *list[MAX_FILES];
    static long long values[MAX_FILES];
    int matched = collect_records(store, module, list, MAX_FILES);
    long long total = 0;
    long long covered = 0;
    for (int i = 0; i < matched; ++i) {
        values[i] = record_bp(list[i]);
        total += list[i]->total;
        covered += list[i]->covered;
    }
    qsort(values, (size_t)matched, sizeof(long long), compare_value);
    long long count = matched;
    long long mean_bp = 0;
    long long median_bp = 0;
    long long min_bp = 0;
    long long max_bp = 0;
    long long low = 0;
    if (count > 0) {
        long long sum = 0;
        for (int i = 0; i < matched; ++i) {
            sum += values[i];
        }
        mean_bp = sum / count;
        min_bp = values[0];
        max_bp = values[matched - 1];
        long long middle = count / 2;
        if (count % 2 == 1) {
            median_bp = values[middle];
        } else {
            median_bp = (values[middle - 1] + values[middle]) / 2;
        }
        for (int i = 0; i < matched; ++i) {
            if (values[i] < 5000) {
                low += 1;
            }
        }
    }
    printf("STATS files=%lld total=%lld covered=%lld mean_bp=%lld", count, total, covered, mean_bp);
    printf(" median_bp=%lld min_bp=%lld max_bp=%lld low=%lld\n", median_bp, min_bp, max_bp, low);
}

void handle_heat(Store *store, char tokens[MAX_TOKENS][TOKEN_MAX], int argc) {
    if (!expect_args(argc, 0, 1)) {
        printf("ERR SYNTAX\n");
        return;
    }
    char module[TOKEN_MAX];
    if (!parse_module(tokens, argc, 0, module)) {
        printf("ERR ARG\n");
        return;
    }
    static Record *list[MAX_FILES];
    int count = collect_records(store, module, list, MAX_FILES);
    qsort(list, (size_t)count, sizeof(Record *), compare_id);
    printf("HEAT %d\n", count);
    for (int i = 0; i < count; ++i) {
        long long bp = record_bp(list[i]);
        printf("%s %s %lld\n", list[i]->file_id, band_for(bp), bp);
    }
}
