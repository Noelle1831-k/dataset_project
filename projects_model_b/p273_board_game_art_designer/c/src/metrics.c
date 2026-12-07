#include "common.h"

void sl_init(StrList *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

void sl_free(StrList *list) {
    for (size_t i = 0; i < list->count; ++i) free(list->items[i]);
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

bool sl_push(StrList *list, const char *text) {
    if (list->count == list->capacity) {
        size_t next = list->capacity == 0 ? 4 : list->capacity * 2;
        char **items = (char **)realloc(list->items, next * sizeof(char *));
        if (items == NULL) return false;
        list->items = items;
        list->capacity = next;
    }
    size_t len = strlen(text);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) return false;
    memcpy(copy, text, len + 1);
    list->items[list->count] = copy;
    list->count += 1;
    return true;
}

int64_t met_floor_mean(const int64_t *values, size_t count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (size_t i = 0; i < count; ++i) total += values[i];
    return total / (int64_t)count;
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t met_median(const int64_t *values, size_t count) {
    if (count == 0) return 0;
    int64_t *ordered = (int64_t *)malloc(count * sizeof(int64_t));
    if (ordered == NULL) return 0;
    memcpy(ordered, values, count * sizeof(int64_t));
    qsort(ordered, count, sizeof(int64_t), compare_i64);
    size_t middle = count / 2;
    int64_t result = (count % 2 == 1) ? ordered[middle] : (ordered[middle - 1] + ordered[middle]) / 2;
    free(ordered);
    return result;
}

void met_format_asset(const Asset *asset, char *out, size_t size) {
    snprintf(out, size, "ASSET id=%s kind=%s palette=%" PRId64 " complexity=%" PRId64
        " score=%" PRId64 " status=%s rev=%" PRId64,
        asset->id, asset->kind, asset->palette, asset->complexity,
        asset->score, asset->status, asset->rev);
}

void met_format_rank(int64_t rank, const Asset *asset, char *out, size_t size) {
    snprintf(out, size, "RANK rank=%" PRId64 " id=%s score=%" PRId64 " complexity=%" PRId64,
        rank, asset->id, asset->score, asset->complexity);
}

void met_report(const Registry *registry, char *out, size_t size) {
    int64_t draft = 0, review = 0, approved = 0, archived = 0;
    int64_t top = 0;
    for (size_t i = 0; i < registry->count; ++i) {
        const Asset *asset = &registry->items[i];
        if (strcmp(asset->status, "DRAFT") == 0) draft += 1;
        if (strcmp(asset->status, "REVIEW") == 0) review += 1;
        if (strcmp(asset->status, "APPROVED") == 0) approved += 1;
        if (strcmp(asset->status, "ARCHIVED") == 0) archived += 1;
        if (asset->score > top) top = asset->score;
    }
    int64_t *scores = NULL;
    if (registry->count > 0) scores = (int64_t *)malloc(registry->count * sizeof(int64_t));
    for (size_t i = 0; i < registry->count; ++i) scores[i] = registry->items[i].score;
    snprintf(out, size, "REPORT total=%zu draft=%" PRId64 " review=%" PRId64 " approved=%" PRId64
        " archived=%" PRId64 " avg_score=%" PRId64 " median_score=%" PRId64
        " max_score=%" PRId64 " alerts=%" PRId64,
        registry->count, draft, review, approved, archived,
        met_floor_mean(scores, registry->count), met_median(scores, registry->count),
        top, registry->alerts);
    free(scores);
}
