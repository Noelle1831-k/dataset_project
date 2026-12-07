#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const DecoRecord *a = (const DecoRecord *)left;
    const DecoRecord *b = (const DecoRecord *)right;
    if (a->area != b->area) {
        return a->area > b->area ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void run_top(Store *store, int limit, const char *kind, Lines *lines) {
    int count = 0;
    DecoRecord *records = store_records(store, &count);
    DecoRecord *kept = NULL;
    int kept_count = 0;
    if (count > 0) {
        kept = (DecoRecord *)malloc((size_t)count * sizeof(DecoRecord));
    }
    for (int i = 0; i < count; ++i) {
        if (kind[0] == '\0' || strcmp(records[i].kind, kind) == 0) {
            kept[kept_count] = records[i];
            kept_count += 1;
        }
    }
    if (kept_count > 1) {
        qsort(kept, (size_t)kept_count, sizeof(DecoRecord), compare_rank);
    }
    int shown = limit < kept_count ? limit : kept_count;
    char buffer[LINE_BUFFER];
    snprintf(buffer, LINE_BUFFER, "TOP %d", shown);
    lines_push(lines, buffer);
    for (int i = 0; i < shown; ++i) {
        snprintf(buffer, LINE_BUFFER, "R %d %s %d", i + 1, kept[i].id, kept[i].area);
        lines_push(lines, buffer);
    }
    free(records);
    free(kept);
}

typedef struct {
    char key[WORD_BUFFER];
    int count;
} Bucket;

static int compare_bucket(const void *left, const void *right) {
    const Bucket *a = (const Bucket *)left;
    const Bucket *b = (const Bucket *)right;
    if (a->count != b->count) {
        return a->count > b->count ? -1 : 1;
    }
    return strcmp(a->key, b->key);
}

void run_hist(Store *store, const char *field, Lines *lines) {
    int count = 0;
    DecoRecord *records = store_records(store, &count);
    Bucket *buckets = NULL;
    int bucket_count = 0;
    if (count > 0) {
        buckets = (Bucket *)calloc((size_t)count, sizeof(Bucket));
    }
    for (int i = 0; i < count; ++i) {
        const char *key = strcmp(field, "kind") == 0 ? records[i].kind : records[i].color;
        int found = -1;
        for (int j = 0; j < bucket_count; ++j) {
            if (strcmp(buckets[j].key, key) == 0) {
                found = j;
            }
        }
        if (found < 0) {
            snprintf(buckets[bucket_count].key, WORD_BUFFER, "%s", key);
            buckets[bucket_count].count = 1;
            bucket_count += 1;
        } else {
            buckets[found].count += 1;
        }
    }
    if (bucket_count > 1) {
        qsort(buckets, (size_t)bucket_count, sizeof(Bucket), compare_bucket);
    }
    char buffer[LINE_BUFFER];
    snprintf(buffer, LINE_BUFFER, "HIST %d", bucket_count);
    lines_push(lines, buffer);
    for (int i = 0; i < bucket_count; ++i) {
        snprintf(buffer, LINE_BUFFER, "B %s %d", buckets[i].key, buckets[i].count);
        lines_push(lines, buffer);
    }
    free(records);
    free(buckets);
}
