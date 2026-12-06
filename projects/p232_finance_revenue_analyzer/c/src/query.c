#include "app.h"

static int cmp_by_id(const void *left, const void *right) {
    const Source *a = *(const Source *const *)left;
    const Source *b = *(const Source *const *)right;
    return strcmp(a->id, b->id);
}

int gather_sources(Store *st, const char *category, bool filtered, Source **out, int cap) {
    int count = 0;
    for (int i = 0; i < st->count && count < cap; i += 1) {
        Source *source = &st->sources[i];
        if (filtered && strcmp(source->category, category) != 0) {
            continue;
        }
        out[count] = source;
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(Source *), cmp_by_id);
    return count;
}

void list_lines(Store *st, const char *category, bool filtered) {
    Source *rows[MAX_SOURCES];
    int count = gather_sources(st, category, filtered, rows, MAX_SOURCES);
    if (count == 0) {
        printf("NONE\n");
        return;
    }
    for (int i = 0; i < count; i += 1) {
        printf("%s %s %lld %lld\n", rows[i]->id, rows[i]->category, rows[i]->total, rows[i]->target);
    }
}

void show_lines(Store *st, const char *id) {
    if (!valid_id(id)) {
        printf("ERR ID\n");
        return;
    }
    Source *source = store_find(st, id);
    if (source == NULL) {
        printf("ERR MISS\n");
        return;
    }
    printf("SOURCE %s\n", source->id);
    printf("CATEGORY %s\n", source->category);
    printf("TOTAL %lld\n", source->total);
    printf("TARGET %lld\n", source->target);
    printf("BOOKINGS %lld\n", source->count);
}

void filter_lines(Store *st, const char *category) {
    if (!valid_category(category)) {
        printf("ERR CAT\n");
        return;
    }
    list_lines(st, category, true);
}
