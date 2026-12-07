#include "common.h"

static int srch_cmp_primary(const Layer *left, const Layer *right, const FilterOptions *options) {
    int ascending = 0;
    if (options->sort_mode == 0) {
        ascending = strcmp(left->id, right->id);
    } else {
        int64_t a = options->sort_mode == 1 ? left->z : left->coverage;
        int64_t b = options->sort_mode == 1 ? right->z : right->coverage;
        ascending = a < b ? -1 : (a > b ? 1 : 0);
    }
    return options->descending ? -ascending : ascending;
}

static int srch_compare(const Layer *left, const Layer *right, const FilterOptions *options) {
    int primary = srch_cmp_primary(left, right, options);
    if (primary != 0) return primary;
    if (left->z != right->z) return left->z < right->z ? -1 : 1;
    return strcmp(left->id, right->id);
}

static void srch_sort_filtered(Layer *rows, int count, const FilterOptions *options) {
    int index = 0;
    for (index = 1; index < count; index += 1) {
        Layer key = rows[index];
        int pos = index - 1;
        while (pos >= 0 && srch_compare(&rows[pos], &key, options) > 0) {
            rows[pos + 1] = rows[pos];
            pos -= 1;
        }
        rows[pos + 1] = key;
    }
}

int srch_filter(Registry *registry, const FilterOptions *options, Layer *out, int max_out,
                int *out_count) {
    int count = 0;
    int index = 0;
    for (index = 0; index < registry->count && count < max_out; index += 1) {
        Layer *layer = &registry->layers[index];
        if (layer->coverage < options->minimum || layer->coverage > options->maximum) continue;
        if (options->has_z && layer->z != options->z) continue;
        if (options->has_id && strcmp(layer->id, options->id) != 0) continue;
        out[count] = *layer;
        count += 1;
    }
    srch_sort_filtered(out, count, options);
    if ((int64_t)count > options->limit) count = (int)options->limit;
    *out_count = count;
    return count;
}

int srch_leaderboard(Registry *registry, int64_t top_count, Layer *out, int max_out,
                     int *out_count) {
    int count = 0;
    int index = 0;
    for (index = 0; index < registry->count && index < max_out; index += 1) {
        int pos = index - 1;
        Layer key = registry->layers[index];
        while (pos >= 0) {
            const Layer *prior = &out[pos];
            int better = 0;
            if (prior->coverage != key.coverage) better = prior->coverage < key.coverage;
            else if (prior->z != key.z) better = prior->z > key.z;
            else better = strcmp(prior->id, key.id) > 0;
            if (!better) break;
            out[pos + 1] = out[pos];
            pos -= 1;
        }
        out[pos + 1] = key;
        count += 1;
    }
    if ((int64_t)count > top_count) count = (int)top_count;
    *out_count = count;
    return count;
}
