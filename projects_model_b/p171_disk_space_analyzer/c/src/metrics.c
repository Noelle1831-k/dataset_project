#include "common.h"

static int cmp_size(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

void met_summary(const Entry *entries, int count, Summary *summary) {
    int64_t sizes[MAX_ENTRIES];
    memset(summary, 0, sizeof(*summary));
    summary->entries = count;
    snprintf(summary->largest, PATH_CAP, "%s", "-");
    if (count <= 0) {
        return;
    }
    int64_t largest_size = -1;
    for (int i = 0; i < count; i += 1) {
        summary->total += entries[i].size;
        sizes[i] = entries[i].size;
        if (entries[i].size > largest_size ||
            (entries[i].size == largest_size &&
             strcmp(entries[i].path, summary->largest) < 0)) {
            largest_size = entries[i].size;
            snprintf(summary->largest, PATH_CAP, "%s", entries[i].path);
        }
    }
    qsort(sizes, (size_t)count, sizeof(int64_t), cmp_size);
    const int middle = count / 2;
    if (count % 2 == 1) {
        summary->median = sizes[middle];
    } else {
        summary->median = (sizes[middle - 1] + sizes[middle]) / 2;
    }
    summary->mean = summary->total / count;
}

int met_report(const Summary *summary, char *buffer, int cap) {
    return snprintf(buffer, (size_t)cap,
                    "OK REPORT entries=%" PRId64 " total=%" PRId64
                    " mean=%" PRId64 " median=%" PRId64 " largest=%s",
                    summary->entries, summary->total, summary->mean,
                    summary->median, summary->largest);
}

int met_item(const Entry *entry, char *buffer, int cap) {
    return snprintf(buffer, (size_t)cap, "ITEM path=%s size=%" PRId64 " kind=%s",
                    entry->path, entry->size, entry->kind);
}
