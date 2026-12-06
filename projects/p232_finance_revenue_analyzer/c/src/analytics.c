#include "app.h"

static int cmp_long_long(const void *left, const void *right) {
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

static int cmp_category(const void *left, const void *right) {
    const CatRow *a = (const CatRow *)left;
    const CatRow *b = (const CatRow *)right;
    return strcmp(a->name, b->name);
}

long long median_of(const long long *values, int n) {
    if (n <= 0) {
        return 0;
    }
    long long copy[MAX_SOURCES];
    memcpy(copy, values, sizeof(long long) * (size_t)n);
    qsort(copy, (size_t)n, sizeof(long long), cmp_long_long);
    int middle = n / 2;
    if (n % 2 == 1) {
        return copy[middle];
    }
    return (copy[middle - 1] + copy[middle]) / 2;
}

static int collect_categories(Store *st, CatRow *rows) {
    int count = 0;
    for (int i = 0; i < st->count; i += 1) {
        Source *source = &st->sources[i];
        int slot = -1;
        for (int j = 0; j < count; j += 1) {
            if (strcmp(rows[j].name, source->category) == 0) {
                slot = j;
                break;
            }
        }
        if (slot < 0) {
            slot = count;
            copy_text(rows[slot].name, sizeof(rows[slot].name), source->category);
            rows[slot].total = 0;
            rows[slot].count = 0;
            count += 1;
        }
        rows[slot].total += source->total;
        rows[slot].count += 1;
    }
    qsort(rows, (size_t)count, sizeof(CatRow), cmp_category);
    return count;
}

void stats_lines(Store *st) {
    Source *rows[MAX_SOURCES];
    int size = gather_sources(st, "", false, rows, MAX_SOURCES);
    if (size == 0) {
        printf("NONE\n");
        return;
    }
    long long total = 0;
    long long target = 0;
    long long over = 0;
    long long under = 0;
    long long met = 0;
    long long values[MAX_SOURCES];
    for (int i = 0; i < size; i += 1) {
        Source *source = rows[i];
        total += source->total;
        target += source->target;
        values[i] = source->total;
        if (source->total > source->target) {
            over += 1;
        } else if (source->total < source->target) {
            under += 1;
        } else {
            met += 1;
        }
    }
    printf("COUNT %d\n", size);
    printf("TOTAL %lld\n", total);
    printf("TARGET %lld\n", target);
    printf("GAP %lld\n", total - target);
    printf("MEAN %lld\n", total / (long long)size);
    printf("MEDIAN %lld\n", median_of(values, size));
    printf("OVER %lld\n", over);
    printf("UNDER %lld\n", under);
    printf("MET %lld\n", met);
    CatRow cats[CAT_LEN];
    int cat_count = collect_categories(st, cats);
    const char *best_name = "";
    long long best_sum = 0;
    for (int i = 0; i < cat_count; i += 1) {
        printf("CAT %s %lld %lld\n", cats[i].name, cats[i].total, cats[i].count);
        if (cats[i].total > best_sum) {
            best_name = cats[i].name;
            best_sum = cats[i].total;
        } else if (cats[i].total == best_sum && best_name[0] == '\0') {
            best_name = cats[i].name;
            best_sum = cats[i].total;
        }
    }
    printf("BEST %s %lld\n", best_name, best_sum);
}
