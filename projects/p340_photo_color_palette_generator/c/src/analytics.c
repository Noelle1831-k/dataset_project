#include "app.h"

#include <stdarg.h>

void lines_addf(Lines *out, const char *fmt, ...) {
    if (out->count >= MAX_LINES) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out->text[out->count], MAX_LINE_LEN, fmt, args);
    va_end(args);
    out->count += 1;
}

int complement_color(int packed) {
    int red = 255 - channel_of(packed, 16);
    int green = 255 - channel_of(packed, 8);
    int blue = 255 - channel_of(packed, 0);
    return pack_color(red, green, blue);
}

void render_palette(Lines *out, const char *verb, const char *ident,
                    const BinRow *rows, int count, bool invert) {
    lines_addf(out, "%s %s %d", verb, ident, count);
    for (int i = 0; i < count; i += 1) {
        int packed = pack_color(rows[i].red, rows[i].green, rows[i].blue);
        if (invert) {
            packed = complement_color(packed);
        }
        char text[8];
        hex_text(packed, text, sizeof(text));
        lines_addf(out, "%s %d", text, rows[i].count);
    }
}

void stats_line(const Image *image, const int *colors, int count, char *out, size_t cap) {
    if (count == 0) {
        snprintf(out, cap, "STATS %s 0 0 0 0 0 -1 -1 0", image->ident);
        return;
    }
    long long sums[3];
    channel_totals(colors, count, sums);
    int distinct = distinct_count(colors, count);
    int low = 0;
    int high = 0;
    luminance_range(colors, count, &low, &high);
    int bins = occupied_bins(colors, count);
    snprintf(out, cap, "STATS %s %d %d %lld %lld %lld %d %d %d",
             image->ident, count, distinct,
             sums[0] / count, sums[1] / count, sums[2] / count,
             low, high, bins);
}

void cmd_stats(Store *state, const Command *cmd, Lines *out) {
    if (cmd->argc != 1) {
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
    int count = 0;
    int *colors = collect_colors(image, &count);
    char text[MAX_LINE_LEN];
    stats_line(image, colors, count, text, sizeof(text));
    lines_addf(out, "%s", text);
    free(colors);
}
