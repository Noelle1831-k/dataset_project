#include "common.h"

static int compare_id(const void *left, const void *right)
{
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    return strcmp(a->id, b->id);
}

static int compare_rank(const void *left, const void *right)
{
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->uses != b->uses) {
        return a->uses > b->uses ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

size_t srch_filter(const Registry *registry, const char *category,
                   const char *source, Record *out, size_t capacity)
{
    size_t count = 0;
    for (size_t index = 0; index < registry->count && count < capacity; ++index) {
        const Record *record = &registry->items[index];
        if (strcmp(record->category, category) == 0 &&
            (source == NULL || strcmp(record->from, source) == 0)) {
            out[count++] = *record;
        }
    }
    qsort(out, count, sizeof(Record), compare_id);
    return count;
}

size_t srch_leaderboard(const Registry *registry, const char *category,
                        int64_t k, Record *out, size_t capacity)
{
    size_t count = 0;
    for (size_t index = 0; index < registry->count && count < capacity; ++index) {
        const Record *record = &registry->items[index];
        if (strcmp(record->category, category) == 0) {
            out[count++] = *record;
        }
    }
    qsort(out, count, sizeof(Record), compare_rank);
    if (k >= 0 && (size_t)k < count) {
        count = (size_t)k;
    }
    return count;
}

size_t srch_category_total(const Registry *registry, const char *category)
{
    size_t total = 0;
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].category, category) == 0) {
            ++total;
        }
    }
    return total;
}
