#include "app.h"

int record_cmp(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->size != b->size) {
        return a->size > b->size ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int sort_records(Record *records, int count) {
    if (count > 1) {
        qsort(records, (size_t)count, sizeof(Record), record_cmp);
    }
    return count;
}

int select_top(const Store *store, long long limit, Record *out) {
    int total = store->count;
    for (int i = 0; i < total; i += 1) {
        out[i] = store->items[i];
    }
    sort_records(out, total);
    if (limit < (long long)total) {
        return (int)limit;
    }
    return total;
}

void cmd_top_lines(const Store *store, long long limit, Lines *out) {
    int total = store->count;
    Record *ordered = NULL;
    if (total > 0) {
        ordered = (Record *)malloc(sizeof(Record) * (size_t)total);
        if (ordered == NULL) {
            lines_push(out, "ERR BAD_ARG");
            return;
        }
    }
    int count = select_top(store, limit, ordered);
    lines_pushf(out, "OK %d", count);
    for (int i = 0; i < count; i += 1) {
        lines_pushf(out, "%s %lld %s", ordered[i].id, ordered[i].size, ordered[i].path);
    }
    free(ordered);
}

long long rank_of(const Store *store, const char *fid) {
    int total = store->count;
    if (total <= 0) {
        return 0;
    }
    Record *ordered = (Record *)malloc(sizeof(Record) * (size_t)total);
    if (ordered == NULL) {
        return 0;
    }
    for (int i = 0; i < total; i += 1) {
        ordered[i] = store->items[i];
    }
    sort_records(ordered, total);
    long long position = 1;
    for (int i = 0; i < total; i += 1) {
        if (strcmp(ordered[i].id, fid) == 0) {
            free(ordered);
            return position;
        }
        position += 1;
    }
    free(ordered);
    return 0;
}
