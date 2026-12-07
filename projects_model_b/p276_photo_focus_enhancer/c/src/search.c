#include "common.h"

static int64_t metric_value(const Metrics *stats, const char *key) {
    if (strcmp(key, "mean") == 0) {
        return stats->mean;
    }
    if (strcmp(key, "contrast") == 0) {
        return stats->contrast;
    }
    return stats->score;
}

int srch_collect(Registry *reg, const char *key, int64_t low, int64_t high, Row *rows) {
    int count = 0;
    for (int index = 0; index < reg->count; index++) {
        Asset *asset = &reg->items[index];
        if (asset->current.count == 0) {
            continue;
        }
        Metrics stats;
        met_evaluate(&asset->current, asset->base, asset->intensity, &stats);
        int64_t value = metric_value(&stats, key);
        if (value < low || value > high) {
            continue;
        }
        rows[count].value = value;
        rows[count].asset = asset;
        rows[count].stats = stats;
        count++;
    }
    return count;
}

void srch_order(Row *rows, int count, bool descending) {
    for (int index = 1; index < count; index++) {
        Row pending = rows[index];
        int position = index - 1;
        while (position >= 0) {
            bool after = descending ? rows[position].value < pending.value
                                    : rows[position].value > pending.value;
            if (rows[position].value == pending.value) {
                after = strcmp(rows[position].asset->id, pending.asset->id) > 0;
            }
            if (!after) {
                break;
            }
            rows[position + 1] = rows[position];
            position--;
        }
        rows[position + 1] = pending;
    }
}

int srch_top_k(Row *rows, int count, int64_t limit) {
    (void)rows;
    if (limit <= 0 || limit >= (int64_t)count) {
        return count;
    }
    return (int)limit;
}
