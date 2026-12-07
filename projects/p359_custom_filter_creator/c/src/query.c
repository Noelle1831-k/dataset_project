#include "app.h"

void handle_query(State *state, char **tokens, int count, char *out) {
    if (count != 2) {
        sprintf(out, "ERR SYNTAX");
        return;
    }
    char *image_id = tokens[1];
    if (!valid_id(image_id)) {
        sprintf(out, "ERR ARG");
        return;
    }
    Image *image = find_image(state, image_id);
    if (image == NULL) {
        sprintf(out, "ERR NOTFOUND");
        return;
    }
    int pixels = image->w * image->h;
    Metrics metrics = grid_metrics(image->grid, pixels);
    sprintf(out, "OK QUERY %s %d %d %lld %d %d %d %d", image_id, image->w, image->h,
            metrics.checksum, metrics.mean, metrics.min_value, metrics.max_value,
            metrics.median);
}

void handle_hist(State *state, char **tokens, int count, char *out) {
    if (count != 3) {
        sprintf(out, "ERR SYNTAX");
        return;
    }
    char *image_id = tokens[1];
    if (!valid_id(image_id)) {
        sprintf(out, "ERR ARG");
        return;
    }
    long long bins = 0;
    if (!parse_int(tokens[2], &bins)) {
        sprintf(out, "ERR ARG");
        return;
    }
    if (!in_range(bins, 1, 16)) {
        sprintf(out, "ERR DOMAIN");
        return;
    }
    Image *image = find_image(state, image_id);
    if (image == NULL) {
        sprintf(out, "ERR NOTFOUND");
        return;
    }
    int counts[16];
    int slot = 0;
    while (slot < 16) {
        counts[slot] = 0;
        slot += 1;
    }
    int pixels = image->w * image->h;
    int index = 0;
    for (index = 0; index < pixels; index += 1) {
        int bucket = (int)(((long long)image->grid[index] * bins) / 256);
        counts[bucket] += 1;
    }
    int offset = sprintf(out, "HIST %s %lld", image_id, bins);
    index = 0;
    while (index < (int)bins) {
        offset += sprintf(out + offset, "\n%d %d", index, counts[index]);
        index += 1;
    }
}

void handle_preview(State *state, char **tokens, int count, char *out) {
    if (count != 3) {
        sprintf(out, "ERR SYNTAX");
        return;
    }
    char *image_id = tokens[1];
    char *filter_id = tokens[2];
    if (!valid_id(image_id) || !valid_id(filter_id)) {
        sprintf(out, "ERR ARG");
        return;
    }
    Image *image = find_image(state, image_id);
    if (image == NULL) {
        sprintf(out, "ERR NOTFOUND");
        return;
    }
    Filter *preset = find_filter(state, filter_id);
    if (preset == NULL) {
        sprintf(out, "ERR NOTFOUND");
        return;
    }
    int pixels = image->w * image->h;
    int *scratch = (int *)malloc(sizeof(int) * (size_t)pixels);
    if (scratch == NULL) {
        sprintf(out, "ERR CAPACITY");
        return;
    }
    if (!transform_grid(image->grid, image->w, image->h, preset, scratch)) {
        free(scratch);
        sprintf(out, "ERR CAPACITY");
        return;
    }
    Metrics metrics = grid_metrics(scratch, pixels);
    sprintf(out, "OK PREVIEW %s %s %lld %d %d %d", image_id, filter_id,
            metrics.checksum, metrics.mean, metrics.min_value, metrics.max_value);
    free(scratch);
}
