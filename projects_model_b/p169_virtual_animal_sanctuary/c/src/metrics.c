#include "common.h"

static int compare_values(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void met_sort_values(int64_t *values, int count)
{
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
}

void met_render_row(const Animal *animal, char *out, size_t out_len)
{
    snprintf(out, out_len,
             "ROW id=%s species=%s habitat=%s status=%s wellness=%" PRId64
             " health=%" PRId64 " score=%" PRId64,
             animal->ident, animal->species, animal->habitat,
             animal->status == STATUS_ACTIVE ? "active" : "released",
             animal->wellness, animal->health, dom_score(animal));
}

int64_t met_mean(const int64_t *values, int count)
{
    int64_t total = 0;
    int index;
    if (count <= 0) {
        return 0;
    }
    for (index = 0; index < count; index++) {
        total += values[index];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count)
{
    int64_t ordered[MAX_ANIMALS];
    int middle;
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    met_sort_values(ordered, count);
    middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int64_t met_p90(const int64_t *values, int count)
{
    int64_t ordered[MAX_ANIMALS];
    int index;
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    met_sort_values(ordered, count);
    index = ((count - 1) * 90) / 100;
    return ordered[index];
}

void met_summarize(const Registry *registry, char *out, size_t out_len)
{
    int64_t values[MAX_ANIMALS];
    int64_t mean;
    int64_t outliers = 0;
    int64_t conservation = 0;
    int64_t total = (int64_t)registry->count;
    int index;

    for (index = 0; index < registry->count; index++) {
        values[index] = registry->animals[index].wellness;
    }
    mean = met_mean(values, registry->count);
    for (index = 0; index < registry->count; index++) {
        if (dom_is_outlier(values[index], mean)) {
            outliers += 1;
        }
    }
    if (total > 0) {
        conservation = registry->released * CONSERVATION_SCALE / total;
    }
    snprintf(out, out_len,
             "OK STATS total=%" PRId64 " active=%" PRId64 " released=%" PRId64
             " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
             " outliers=%" PRId64 " conservation=%" PRId64,
             total, registry->active, registry->released, mean,
             met_median(values, registry->count),
             met_p90(values, registry->count), outliers, conservation);
}
