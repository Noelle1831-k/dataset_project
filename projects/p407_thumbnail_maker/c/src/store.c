#include "app.h"

void state_init(State *state) {
    memset(state, 0, sizeof(State));
}

int find_index(const State *state, const char *asset_id) {
    for (int index = 0; index < state->asset_count; ++index) {
        if (strcmp(state->assets[index].id, asset_id) == 0) {
            return index;
        }
    }
    return -1;
}

Asset *get_asset(State *state, const char *asset_id) {
    int index = find_index(state, asset_id);
    if (index < 0) {
        return NULL;
    }
    return &state->assets[index];
}

const Asset *get_asset_const(const State *state, const char *asset_id) {
    int index = find_index(state, asset_id);
    if (index < 0) {
        return NULL;
    }
    return &state->assets[index];
}

bool has_capacity(const State *state) {
    return state->asset_count < MAX_ASSETS;
}

void build_asset(Asset *asset, const char *asset_id, int width, int height,
                 const Color *color) {
    memset(asset, 0, sizeof(Asset));
    memcpy(asset->id, asset_id, strlen(asset_id) + 1);
    asset->width = width;
    asset->height = height;
    asset->bg = *color;
    asset->last_format = FMT_NONE;
    asset->exports = 0;
}

void build_layer(Layer *layer, int kind, int x, int y, int w, int h,
                 const Color *color, const char *label, int label_len) {
    memset(layer, 0, sizeof(Layer));
    layer->kind = kind;
    layer->x = x;
    layer->y = y;
    layer->w = w;
    layer->h = h;
    layer->color = *color;
    layer->label_len = label_len;
    if (label_len > 0) {
        memcpy(layer->label, label, (size_t)label_len);
    }
    layer->label[label_len] = '\0';
}

void remove_asset_at(State *state, int index) {
    if (index < 0 || index >= state->asset_count) {
        return;
    }
    int after = state->asset_count - index - 1;
    if (after > 0) {
        memmove(&state->assets[index], &state->assets[index + 1],
                (size_t)after * sizeof(Asset));
    }
    state->asset_count -= 1;
}
