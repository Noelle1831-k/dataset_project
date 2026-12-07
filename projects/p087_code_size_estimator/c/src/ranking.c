#include "app.h"

static const char *sort_metric = "loc";

int metric_value(const FileEntry *entry, const char *metric) {
    int code = code_lines(entry);
    if (strcmp(metric, "loc") == 0) {
        return entry->loc;
    }
    if (strcmp(metric, "code") == 0) {
        return code;
    }
    if (strcmp(metric, "blank") == 0) {
        return entry->blank;
    }
    if (strcmp(metric, "comment") == 0) {
        return entry->comment;
    }
    if (strcmp(metric, "cplx") == 0) {
        return entry->cplx;
    }
    if (strcmp(metric, "density") == 0) {
        return (code * 10000) / entry->loc;
    }
    return (entry->cplx * 100) / entry->loc;
}

static int compare_rank(const void *left, const void *right) {
    const FileEntry *a = (const FileEntry *)left;
    const FileEntry *b = (const FileEntry *)right;
    int va = metric_value(a, sort_metric);
    int vb = metric_value(b, sort_metric);
    if (va != vb) {
        return va > vb ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_entries(const Store *store, int k, const char *metric,
                 FileEntry *out, int capacity) {
    int count = 0;
    int index = 0;
    for (index = 0; index < store->count && count < capacity; index += 1) {
        out[count] = store->items[index];
        count += 1;
    }
    sort_metric = metric;
    qsort(out, (size_t)count, sizeof(FileEntry), compare_rank);
    if (count > k) {
        count = k;
    }
    return count;
}

void format_rank(const FileEntry *entries, int count, const char *metric,
                 char *buffer, size_t cap) {
    size_t used = 0;
    int index = 0;
    if (count <= 0) {
        snprintf(buffer, cap, "OK RANK 0");
        return;
    }
    used = (size_t)snprintf(buffer, cap, "OK RANK %d", count);
    for (index = 0; index < count && used + 32 < cap; index += 1) {
        used += (size_t)snprintf(buffer + used, cap - used, " %s:%d",
                                 entries[index].id,
                                 metric_value(&entries[index], metric));
    }
}
