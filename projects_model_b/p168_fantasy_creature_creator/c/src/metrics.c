#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int compare_species(const void *left, const void *right) {
    const SpCount *a = (const SpCount *)left;
    const SpCount *b = (const SpCount *)right;
    return strcmp(a->name, b->name);
}

void met_evaluate(const Creature *items, int count, MetStats *out) {
    int64_t *values = (int64_t *)malloc((size_t)(count > 0 ? count : 1) * sizeof(int64_t));
    int index = 0;
    int64_t total = 0;
    memset(out, 0, sizeof(MetStats));
    out->count = count;
    if (values == NULL) return;
    while (index < count) {
        values[index] = dom_score(&items[index]);
        total += values[index];
        index += 1;
    }
    if (count == 0) {
        free(values);
        return;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    out->mean = total / count;
    out->median = count % 2 == 1 ? values[count / 2]
        : (values[count / 2 - 1] + values[count / 2]) / 2;
    out->p90 = values[((count - 1) * 90) / 100];
    out->min = values[0];
    out->max = values[count - 1];
    int64_t dispersion = 0;
    index = 0;
    while (index < count) {
        dispersion += values[index] > out->mean ? values[index] - out->mean
            : out->mean - values[index];
        index += 1;
    }
    int64_t deviation = dispersion / count;
    if (deviation > 0) {
        index = 0;
        while (index < count) {
            int64_t delta = values[index] > out->mean ? values[index] - out->mean
                : out->mean - values[index];
            if (delta > 2 * deviation) out->outliers += 1;
            index += 1;
        }
    }
    free(values);
}

int met_species_counts(const Creature *items, int count, SpCount *out, int cap) {
    int unique = 0;
    int index = 0;
    while (index < count) {
        int scan = 0;
        while (scan < unique && strcmp(out[scan].name, items[index].species) != 0) {
            scan += 1;
        }
        if (scan == unique) {
            if (unique >= cap) break;
            snprintf(out[unique].name, NAME_LEN, "%s", items[index].species);
            out[unique].count = 0;
            unique += 1;
        }
        out[scan].count += 1;
        index += 1;
    }
    qsort(out, (size_t)unique, sizeof(SpCount), compare_species);
    return unique;
}

void met_format(const MetStats *stats, const SpCount *counts, int count, char *out,
                size_t cap) {
    size_t used = 0;
    int index = 0;
    used += (size_t)snprintf(out + used, used < cap ? cap - used : 0,
        "STATS count=%" PRId64 " mean=%" PRId64 " median=%" PRId64
        " p90=%" PRId64 " min=%" PRId64 " max=%" PRId64 " outliers=%" PRId64
        " species=[", stats->count, stats->mean, stats->median, stats->p90,
        stats->min, stats->max, stats->outliers);
    while (index < count && used < cap) {
        used += (size_t)snprintf(out + used, cap - used, "%s%s=%" PRId64,
            index == 0 ? "" : ",", counts[index].name, counts[index].count);
        index += 1;
    }
    if (used < cap) snprintf(out + used, cap - used, "]");
}
