#include "app.h"

typedef struct {
    long long total;
    char ext[MAX_PATH_LEN + 1];
    long long count;
} ExtRowC;

static int cmp_sizes(const void *left, const void *right) {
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

static int cmp_ext_rows(const void *left, const void *right) {
    const ExtRowC *a = (const ExtRowC *)left;
    const ExtRowC *b = (const ExtRowC *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    return strcmp(a->ext, b->ext);
}

long long median_size(long long *sizes, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(sizes, (size_t)count, sizeof(long long), cmp_sizes);
    int middle = count / 2;
    if (count % 2 == 1) {
        return sizes[middle];
    }
    return (sizes[middle - 1] + sizes[middle]) / 2;
}

void cmd_stats(Store *store, const Tokens *args, Lines *out) {
    if (args->count > 0) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    long long count = (long long)store->count;
    if (count == 0) {
        lines_push(out, "OK count=0 total=0 mean=0 median=0 max=0 min=0");
        return;
    }
    long long total = store_total(store);
    long long mean = total / count;
    long long *sizes = (long long *)malloc(sizeof(long long) * (size_t)count);
    if (sizes == NULL) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    for (int i = 0; i < store->count; i += 1) {
        sizes[i] = store->items[i].size;
    }
    long long median = median_size(sizes, (int)count);
    long long largest = sizes[0];
    long long smallest = sizes[0];
    for (int i = 0; i < store->count; i += 1) {
        if (sizes[i] > largest) {
            largest = sizes[i];
        }
        if (sizes[i] < smallest) {
            smallest = sizes[i];
        }
    }
    lines_pushf(out,
                "OK count=%lld total=%lld mean=%lld median=%lld max=%lld min=%lld",
                count, total, mean, median, largest, smallest);
    free(sizes);
}

void cmd_ext(Store *store, const Tokens *args, Lines *out) {
    if (args->count > 0) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    int total = store->count;
    ExtRowC *rows = NULL;
    if (total > 0) {
        rows = (ExtRowC *)calloc((size_t)total, sizeof(ExtRowC));
        if (rows == NULL) {
            lines_push(out, "ERR BAD_ARG");
            return;
        }
    }
    int used = 0;
    for (int i = 0; i < total; i += 1) {
        const char *ext = store->items[i].ext;
        int found = -1;
        for (int j = 0; j < used; j += 1) {
            if (strcmp(rows[j].ext, ext) == 0) {
                found = j;
                break;
            }
        }
        if (found < 0) {
            found = used;
            memcpy(rows[found].ext, ext, strlen(ext) + 1);
            rows[found].total = 0;
            rows[found].count = 0;
            used += 1;
        }
        rows[found].count += 1;
        rows[found].total += store->items[i].size;
    }
    if (used > 1) {
        qsort(rows, (size_t)used, sizeof(ExtRowC), cmp_ext_rows);
    }
    lines_pushf(out, "OK %d", used);
    for (int i = 0; i < used; i += 1) {
        lines_pushf(out, "%s %lld %lld", rows[i].ext, rows[i].count, rows[i].total);
    }
    free(rows);
}
