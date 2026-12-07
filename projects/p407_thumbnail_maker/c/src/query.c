#include "app.h"

static const char *format_label(const Asset *asset) {
    if (asset->exports == 0) {
        return "none";
    }
    return format_name(asset->last_format);
}

static void query_rank(const State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    int wanted_count = 0;
    if (!parse_uint(tokens[2], 1, 12, &wanted_count)) {
        snprintf(out, OUT_SIZE, "ERR RANGE");
        return;
    }
    int wanted = FMT_NONE;
    if (count == 4) {
        wanted = parse_format(tokens[3]);
        if (wanted == FMT_NONE) {
            snprintf(out, OUT_SIZE, "ERR FORMAT");
            return;
        }
    }
    const Asset *rows[MAX_ASSETS];
    int row_count = top_assets(state, wanted_count, wanted, rows);
    out[0] = '\0';
    for (int i = 0; i < row_count; ++i) {
        size_t used = strlen(out);
        snprintf(out + used, OUT_SIZE - used, "RANK %d %s %d %d %s\n",
                 i + 1, rows[i]->id, asset_score(rows[i]),
                 rows[i]->width * rows[i]->height, format_label(rows[i]));
    }
    size_t used = strlen(out);
    snprintf(out + used, OUT_SIZE - used, "END %d", row_count);
}

static void query_list(const State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    int wanted = FMT_NONE;
    if (count == 3) {
        wanted = parse_format(tokens[2]);
        if (wanted == FMT_NONE) {
            snprintf(out, OUT_SIZE, "ERR FORMAT");
            return;
        }
    }
    const Asset *picked[MAX_ASSETS];
    int picked_count = 0;
    for (int i = 0; i < state->asset_count; ++i) {
        const Asset *asset = &state->assets[i];
        if (wanted == FMT_NONE
            || (asset->exports > 0 && asset->last_format == wanted)) {
            picked[picked_count] = asset;
            picked_count += 1;
        }
    }
    order_assets(picked, picked_count);
    out[0] = '\0';
    size_t used = 0;
    snprintf(out, OUT_SIZE, "LIST %d\n", picked_count);
    for (int i = 0; i < picked_count; ++i) {
        used = strlen(out);
        snprintf(out + used, OUT_SIZE - used, "ITEM %s %d %d %d %s\n",
                 picked[i]->id, picked[i]->width, picked[i]->height,
                 picked[i]->layer_count, format_label(picked[i]));
    }
    used = strlen(out);
    snprintf(out + used, OUT_SIZE - used, "END %d", picked_count);
}

void run_query(const State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (count < 2) {
        snprintf(out, OUT_SIZE, "ERR SYNTAX");
        return;
    }
    if (strcmp(tokens[1], "stats") == 0) {
        if (count != 2) {
            snprintf(out, OUT_SIZE, "ERR SYNTAX");
            return;
        }
        stats_report(state, out);
        return;
    }
    if (strcmp(tokens[1], "rank") == 0) {
        if (count < 3 || count > 4) {
            snprintf(out, OUT_SIZE, "ERR SYNTAX");
            return;
        }
        query_rank(state, tokens, count, out);
        return;
    }
    if (strcmp(tokens[1], "list") == 0) {
        if (count > 3) {
            snprintf(out, OUT_SIZE, "ERR SYNTAX");
            return;
        }
        query_list(state, tokens, count, out);
        return;
    }
    snprintf(out, OUT_SIZE, "ERR SYNTAX");
}
