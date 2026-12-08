#include "common.h"

void out_init(Out *out)
{
    out->items = NULL;
    out->n = 0;
    out->cap = 0;
}

void out_push(Out *out, const char *line)
{
    if (out->n >= out->cap) {
        int grown = out->cap == 0 ? OUT_CAP : out->cap * 2;
        char **fresh = (char **)realloc(out->items, (size_t)grown * sizeof(char *));
        if (fresh == NULL) {
            return;
        }
        out->items = fresh;
        out->cap = grown;
    }
    size_t len = strlen(line);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) {
        return;
    }
    memcpy(copy, line, len + 1);
    out->items[out->n] = copy;
    out->n += 1;
}

void out_free(Out *out)
{
    for (int i = 0; i < out->n; i += 1) {
        free(out->items[i]);
    }
    free(out->items);
    out->items = NULL;
    out->n = 0;
    out->cap = 0;
}

int64_t met_mean_scaled(int64_t total, int64_t count)
{
    if (count <= 0) {
        return 0;
    }
    return (total * 100) / count;
}

int64_t met_median(int64_t *values, int count)
{
    if (count <= 0) {
        return 0;
    }
    for (int i = 0; i < count; i += 1) {
        for (int j = i + 1; j < count; j += 1) {
            if (values[j] < values[i]) {
                int64_t swap = values[i];
                values[i] = values[j];
                values[j] = swap;
            }
        }
    }
    return values[count / 2];
}

int64_t met_percentile(int64_t *values, int count, int64_t pct)
{
    if (count <= 0) {
        return 0;
    }
    for (int i = 0; i < count; i += 1) {
        for (int j = i + 1; j < count; j += 1) {
            if (values[j] < values[i]) {
                int64_t swap = values[i];
                values[i] = values[j];
                values[j] = swap;
            }
        }
    }
    int64_t idx = (pct * (int64_t)count + 99) / 100 - 1;
    if (idx < 0) {
        idx = 0;
    }
    if (idx >= (int64_t)count) {
        idx = (int64_t)count - 1;
    }
    return values[idx];
}

int64_t met_outliers(const int64_t *values, int count, int64_t floor_mean)
{
    int64_t total = 0;
    if (floor_mean <= 0) {
        for (int i = 0; i < count; i += 1) {
            if (values[i] > 0) {
                total += 1;
            }
        }
        return total;
    }
    int64_t threshold = floor_mean * 2;
    for (int i = 0; i < count; i += 1) {
        if (values[i] > threshold) {
            total += 1;
        }
    }
    return total;
}

void met_report(const Registry *reg, Out *out)
{
    char line[256];
    if (reg_node_count(reg) == 0) {
        out_push(out, "ERR EMPTY METRICS");
        return;
    }
    int count = reg_node_count(reg);
    int64_t *values = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (values == NULL) {
        out_push(out, "ERR EMPTY METRICS");
        return;
    }
    int64_t total = 0;
    int64_t min_value = INT64_MAX;
    int64_t max_value = INT64_MIN;
    for (int i = 0; i < count; i += 1) {
        values[i] = reg->nodes[i].loc;
        total += values[i];
        if (values[i] < min_value) {
            min_value = values[i];
        }
        if (values[i] > max_value) {
            max_value = values[i];
        }
    }
    int64_t floor_mean = total / count;
    snprintf(line, sizeof(line),
             "OK METRICS nodes=%d loc_total=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " outliers=%" PRId64,
             count, total, met_mean_scaled(total, count), met_median(values, count),
             met_percentile(values, count, 90), met_outliers(values, count, floor_mean));
    out_push(out, line);
    snprintf(line, sizeof(line), "LOC_RANGE min=%" PRId64 " max=%" PRId64
             " spread=%" PRId64, min_value, max_value, max_value - min_value);
    out_push(out, line);
    free(values);
}
