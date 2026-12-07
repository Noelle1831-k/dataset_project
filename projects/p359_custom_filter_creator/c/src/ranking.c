#include "app.h"

long long metric_value(const Image *image, const char *metric) {
    int pixels = image->w * image->h;
    Metrics metrics = grid_metrics(image->grid, pixels);
    if (strcmp(metric, "range") == 0) {
        return metrics.max_value - metrics.min_value;
    }
    if (strcmp(metric, "checksum") == 0) {
        return metrics.checksum;
    }
    if (strcmp(metric, "median") == 0) {
        return metrics.median;
    }
    return metrics.mean;
}

static int compare_rows(const void *left, const void *right) {
    const RankRow *first = (const RankRow *)left;
    const RankRow *second = (const RankRow *)right;
    if (first->value > second->value) {
        return -1;
    }
    if (first->value < second->value) {
        return 1;
    }
    return strcmp(first->id, second->id);
}

void handle_rank(State *state, char **tokens, int count, char *out) {
    if (count != 3) {
        sprintf(out, "ERR SYNTAX");
        return;
    }
    char *metric = tokens[1];
    if (strcmp(metric, "mean") != 0 && strcmp(metric, "range") != 0 &&
        strcmp(metric, "checksum") != 0 && strcmp(metric, "median") != 0) {
        sprintf(out, "ERR ARG");
        return;
    }
    long long limit = 0;
    if (!parse_int(tokens[2], &limit)) {
        sprintf(out, "ERR ARG");
        return;
    }
    if (!in_range(limit, 1, 1000)) {
        sprintf(out, "ERR DOMAIN");
        return;
    }
    RankRow rows[MAX_IMAGES];
    int total = 0;
    int index = 0;
    while (index < state->image_count) {
        const Image *image = &state->images[index];
        snprintf(rows[total].id, MAX_ID, "%s", image->id);
        rows[total].value = metric_value(image, metric);
        total += 1;
        index += 1;
    }
    if (total > 0) {
        qsort(rows, (size_t)total, sizeof(RankRow), compare_rows);
    }
    int shown = total;
    if ((int)limit < shown) {
        shown = (int)limit;
    }
    int offset = sprintf(out, "RANK %s %d", metric, shown);
    index = 0;
    while (index < shown) {
        offset += sprintf(out + offset, "\n%d %s %lld", index + 1, rows[index].id,
                          rows[index].value);
        index += 1;
    }
}
