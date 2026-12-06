#include "app.h"

static int cmp_by_revenue(const void *left, const void *right) {
    const Source *a = *(const Source *const *)left;
    const Source *b = *(const Source *const *)right;
    if (a->total != b->total) {
        if (a->total < b->total) {
            return 1;
        }
        return -1;
    }
    return strcmp(a->id, b->id);
}

void top_lines(Store *st, const char *count_text) {
    long long count = 0;
    if (!parse_integer(count_text, &count) || count <= 0 || count > MAX_TOP) {
        printf("ERR ARG\n");
        return;
    }
    Source *rows[MAX_SOURCES];
    int size = gather_sources(st, "", false, rows, MAX_SOURCES);
    if (size == 0) {
        printf("NONE\n");
        return;
    }
    qsort(rows, (size_t)size, sizeof(Source *), cmp_by_revenue);
    long long limit = count;
    if (limit > (long long)size) {
        limit = (long long)size;
    }
    for (long long i = 0; i < limit; i += 1) {
        printf("%lld %s %lld\n", i + 1, rows[i]->id, rows[i]->total);
    }
}
