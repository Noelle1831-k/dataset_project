#include "app.h"

static int compare_binrow(const void *left_ptr, const void *right_ptr) {
    const BinRow *left = (const BinRow *)left_ptr;
    const BinRow *right = (const BinRow *)right_ptr;
    if (left->count != right->count) {
        return right->count - left->count;
    }
    return left->key - right->key;
}

void build_bins(const int *colors, int count, BinAccum *bins) {
    for (int i = 0; i < BIN_COUNT; i += 1) {
        bins[i].count = 0;
        bins[i].sum_red = 0;
        bins[i].sum_green = 0;
        bins[i].sum_blue = 0;
    }
    for (int i = 0; i < count; i += 1) {
        int color = colors[i];
        int key = bin_id(color);
        bins[key].count += 1;
        bins[key].sum_red += red_of(color);
        bins[key].sum_green += green_of(color);
        bins[key].sum_blue += blue_of(color);
    }
}

int rank_rows(const int *colors, int count, int limit, BinRow *rows) {
    BinAccum *bins = (BinAccum *)malloc(sizeof(BinAccum) * (size_t)BIN_COUNT);
    if (bins == NULL) {
        return 0;
    }
    build_bins(colors, count, bins);
    int used = 0;
    for (int key = 0; key < BIN_COUNT; key += 1) {
        if (bins[key].count == 0) {
            continue;
        }
        rows[used].count = bins[key].count;
        rows[used].key = key;
        rows[used].red = (int)(bins[key].sum_red / bins[key].count);
        rows[used].green = (int)(bins[key].sum_green / bins[key].count);
        rows[used].blue = (int)(bins[key].sum_blue / bins[key].count);
        used += 1;
    }
    free(bins);
    qsort(rows, (size_t)used, sizeof(BinRow), compare_binrow);
    if (used > limit) {
        used = limit;
    }
    return used;
}

void cmd_palette(Store *state, const Command *cmd, Lines *out, bool invert) {
    const char *verb = invert ? "COMP" : "PALETTE";
    if (cmd->argc != 2) {
        lines_addf(out, "ERR SYNTAX");
        return;
    }
    char ident[17];
    if (!parse_id(cmd->args[0], ident, sizeof(ident))) {
        lines_addf(out, "ERR ARG");
        return;
    }
    Image *image = find_image(state, ident);
    if (image == NULL) {
        lines_addf(out, "ERR ID");
        return;
    }
    long long limit = 0;
    if (!parse_scalar(cmd->args[1], 1, 32, &limit)) {
        lines_addf(out, "ERR ARG");
        return;
    }
    int count = 0;
    int *colors = collect_colors(image, &count);
    if (colors == NULL) {
        lines_addf(out, "%s %s 0", verb, ident);
        return;
    }
    BinRow *rows = (BinRow *)malloc(sizeof(BinRow) * (size_t)BIN_COUNT);
    if (rows == NULL) {
        free(colors);
        lines_addf(out, "%s %s 0", verb, ident);
        return;
    }
    int used = rank_rows(colors, count, (int)limit, rows);
    render_palette(out, verb, ident, rows, used, invert);
    free(rows);
    free(colors);
}
