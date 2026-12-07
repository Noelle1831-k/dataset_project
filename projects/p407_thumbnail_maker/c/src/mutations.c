#include "app.h"

static int clamp_channel(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

static Color apply_tone(const Color *color, int filter) {
    Color out;
    if (filter == FILTER_GRAYSCALE) {
        int lum = (299 * color->r + 587 * color->g + 114 * color->b) / 1000;
        out.r = lum;
        out.g = lum;
        out.b = lum;
    } else if (filter == FILTER_WARM) {
        out.r = clamp_channel(color->r + 20);
        out.g = clamp_channel(color->g + 8);
        out.b = clamp_channel(color->b - 16);
    } else if (filter == FILTER_COOL) {
        out.r = clamp_channel(color->r - 12);
        out.g = clamp_channel(color->g + 6);
        out.b = clamp_channel(color->b + 20);
    } else if (filter == FILTER_BRIGHT) {
        out.r = clamp_channel(color->r + 18);
        out.g = clamp_channel(color->g + 18);
        out.b = clamp_channel(color->b + 18);
    } else if (filter == FILTER_CONTRAST) {
        int values[3] = {color->r, color->g, color->b};
        int shifted[3] = {0, 0, 0};
        for (int i = 0; i < 3; ++i) {
            int delta = values[i] - 128;
            if (delta >= 0) {
                shifted[i] = clamp_channel(128 + (delta * 115) / 100);
            } else {
                shifted[i] = clamp_channel(128 - ((-delta) * 115) / 100);
            }
        }
        out.r = shifted[0];
        out.g = shifted[1];
        out.b = shifted[2];
    } else {
        out.r = clamp_channel(color->r + 14);
        out.g = clamp_channel(color->g - 6);
        out.b = clamp_channel(color->b - 12);
    }
    return out;
}

void cmd_create(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (count != 5) {
        snprintf(out, OUT_SIZE, "ERR SYNTAX");
        return;
    }
    if (!valid_id(tokens[1])) {
        snprintf(out, OUT_SIZE, "ERR ID");
        return;
    }
    int width = 0;
    int height = 0;
    if (!parse_uint(tokens[2], 1, 256, &width)
        || !parse_uint(tokens[3], 1, 256, &height)) {
        snprintf(out, OUT_SIZE, "ERR RANGE");
        return;
    }
    Color color;
    if (!parse_color(tokens[4], &color)) {
        snprintf(out, OUT_SIZE, "ERR COLOR");
        return;
    }
    if (find_index(state, tokens[1]) >= 0) {
        snprintf(out, OUT_SIZE, "ERR DUP");
        return;
    }
    if (!has_capacity(state)) {
        snprintf(out, OUT_SIZE, "ERR LIMIT");
        return;
    }
    record_state(state);
    build_asset(&state->assets[state->asset_count], tokens[1], width, height, &color);
    state->asset_count += 1;
    snprintf(out, OUT_SIZE, "CREATED %s", tokens[1]);
}

void cmd_add(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (count < 8 || count > 9) {
        snprintf(out, OUT_SIZE, "ERR SYNTAX");
        return;
    }
    Asset *asset = get_asset(state, tokens[1]);
    if (asset == NULL) {
        snprintf(out, OUT_SIZE, "ERR NOTFOUND");
        return;
    }
    int kind = parse_kind(tokens[2]);
    if (kind == KIND_INVALID) {
        snprintf(out, OUT_SIZE, "ERR TYPE");
        return;
    }
    int coords[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        if (!parse_uint(tokens[3 + i], 0, 256, &coords[i])) {
            snprintf(out, OUT_SIZE, "ERR RANGE");
            return;
        }
    }
    int x = coords[0];
    int y = coords[1];
    int w = coords[2];
    int h = coords[3];
    if (w < 1 || h < 1 || x + w > asset->width || y + h > asset->height) {
        snprintf(out, OUT_SIZE, "ERR BOUNDS");
        return;
    }
    Color color;
    if (!parse_color(tokens[7], &color)) {
        snprintf(out, OUT_SIZE, "ERR COLOR");
        return;
    }
    char label[17] = "";
    int label_len = 0;
    if (kind == KIND_TEXT) {
        if (count != 9 || !parse_label(tokens[8], label, &label_len)) {
            snprintf(out, OUT_SIZE, "ERR SYNTAX");
            return;
        }
    } else if (count == 9) {
        snprintf(out, OUT_SIZE, "ERR SYNTAX");
        return;
    }
    if (asset->layer_count >= MAX_LAYERS) {
        snprintf(out, OUT_SIZE, "ERR LIMIT");
        return;
    }
    record_state(state);
    int index = asset->layer_count;
    build_layer(&asset->layers[index], kind, x, y, w, h, &color, label, label_len);
    asset->layer_count += 1;
    snprintf(out, OUT_SIZE, "ADDED %s %d", asset->id, index);
}

void cmd_filter(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (count != 3) {
        snprintf(out, OUT_SIZE, "ERR SYNTAX");
        return;
    }
    Asset *asset = get_asset(state, tokens[1]);
    if (asset == NULL) {
        snprintf(out, OUT_SIZE, "ERR NOTFOUND");
        return;
    }
    int filter = parse_filter(tokens[2]);
    if (filter == FILTER_INVALID) {
        snprintf(out, OUT_SIZE, "ERR TYPE");
        return;
    }
    record_state(state);
    asset->bg = apply_tone(&asset->bg, filter);
    for (int i = 0; i < asset->layer_count; ++i) {
        asset->layers[i].color = apply_tone(&asset->layers[i].color, filter);
    }
    asset->filters += 1;
    snprintf(out, OUT_SIZE, "FILTERED %s %s", asset->id, filter_name(filter));
}

void cmd_remove(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (count < 2 || count > 3) {
        snprintf(out, OUT_SIZE, "ERR SYNTAX");
        return;
    }
    Asset *asset = get_asset(state, tokens[1]);
    if (asset == NULL) {
        snprintf(out, OUT_SIZE, "ERR NOTFOUND");
        return;
    }
    if (count == 2) {
        int index = find_index(state, tokens[1]);
        record_state(state);
        remove_asset_at(state, index);
        snprintf(out, OUT_SIZE, "DROPPED %s", tokens[1]);
        return;
    }
    int index = 0;
    if (!parse_uint(tokens[2], 0, MAX_LAYERS - 1, &index)) {
        snprintf(out, OUT_SIZE, "ERR RANGE");
        return;
    }
    if (index >= asset->layer_count) {
        snprintf(out, OUT_SIZE, "ERR INDEX");
        return;
    }
    record_state(state);
    int after = asset->layer_count - index - 1;
    if (after > 0) {
        memmove(&asset->layers[index], &asset->layers[index + 1],
                (size_t)after * sizeof(Layer));
    }
    asset->layer_count -= 1;
    snprintf(out, OUT_SIZE, "REMOVED %s %d", asset->id, index);
}
