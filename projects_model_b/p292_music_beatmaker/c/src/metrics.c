#include "common.h"

static void sort_ints(int *values, int count) {
    for (int index = 1; index < count; ++index) {
        int key = values[index];
        int cursor = index - 1;
        while (cursor >= 0 && values[cursor] > key) {
            values[cursor + 1] = values[cursor];
            cursor -= 1;
        }
        values[cursor + 1] = key;
    }
}

int met_median(int *values, int count) {
    if (count == 0) return 0;
    sort_ints(values, count);
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

int met_percentile(int *values, int count, int percent) {
    if (count == 0) return 0;
    sort_ints(values, count);
    int index = (percent * count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= count) index = count - 1;
    return values[index];
}

void met_summary(const Registry *repo, const Config *config, char *out, size_t cap) {
    PatternList list;
    reg_all(repo, &list);
    Aggregate aggregate = reg_aggregate(repo);
    int density_total = 0;
    int hit_counts[PATT_MAX];
    for (int index = 0; index < list.count; ++index) {
        density_total += dom_density(list.items[index]);
        hit_counts[index] = dom_hits(list.items[index]);
    }
    int mean_density = list.count == 0 ? 0 : density_total / list.count;
    snprintf(out, cap,
             "SUMMARY patterns=%d hits=%d mean_density=%d median_hits=%d p90_hits=%d "
             "mutations=%d placements=%d bpm=%d swing=%d quantize=%d",
             aggregate.patterns, aggregate.hits, mean_density,
             met_median(hit_counts, list.count), met_percentile(hit_counts, list.count, 90),
             aggregate.mutations, aggregate.placements, config->bpm, config->swing,
             config->quantize);
}

void met_leaderboard(const PatternList *list, const char *metric, const Config *config,
                     Lines *out) {
    lines_reset(out);
    if (list->count == 0) {
        lines_add(out, "NONE");
        return;
    }
    for (int index = 0; index < list->count; ++index) {
        lines_add(out, "RANK %d id=%s metric=%s score=%d", index + 1,
                  list->items[index]->ident, metric,
                  srch_score(list->items[index], metric, config));
    }
}

void met_inspect(const Pattern *pattern, char *out, size_t cap) {
    dom_inspect(pattern, out, cap);
}
