#include "app.h"

static void copy_text(char *dst, const char *src, int size) {
    snprintf(dst, (size_t)size, "%s", src);
}

void init_state(State *state) {
    memset(state, 0, sizeof(State));
    state->history = NULL;
}

Image *find_image(State *state, const char *image_id) {
    int index = 0;
    while (index < state->image_count) {
        if (strcmp(state->images[index].id, image_id) == 0) {
            return &state->images[index];
        }
        index += 1;
    }
    return NULL;
}

Filter *find_filter(State *state, const char *filter_id) {
    int index = 0;
    while (index < state->filter_count) {
        if (strcmp(state->filters[index].id, filter_id) == 0) {
            return &state->filters[index];
        }
        index += 1;
    }
    return NULL;
}

Image *add_image(State *state, const char *image_id, int width, int height, int *grid) {
    if (state->image_count >= MAX_IMAGES) {
        return NULL;
    }
    Image *image = &state->images[state->image_count];
    copy_text(image->id, image_id, MAX_ID);
    image->w = width;
    image->h = height;
    image->grid = grid;
    state->image_count += 1;
    return image;
}

Filter *add_filter(State *state, const char *filter_id, int brightness, int contrast,
                   int saturation, int blur) {
    if (state->filter_count >= MAX_FILTERS) {
        return NULL;
    }
    Filter *preset = &state->filters[state->filter_count];
    copy_text(preset->id, filter_id, MAX_ID);
    preset->brightness = brightness;
    preset->contrast = contrast;
    preset->saturation = saturation;
    preset->blur = blur;
    state->filter_count += 1;
    return preset;
}

void remove_image(State *state, const char *image_id) {
    int index = 0;
    while (index < state->image_count) {
        if (strcmp(state->images[index].id, image_id) == 0) {
            free(state->images[index].grid);
            int move = index;
            while (move + 1 < state->image_count) {
                state->images[move] = state->images[move + 1];
                move += 1;
            }
            state->image_count -= 1;
            return;
        }
        index += 1;
    }
}

void remove_filter(State *state, const char *filter_id) {
    int index = 0;
    while (index < state->filter_count) {
        if (strcmp(state->filters[index].id, filter_id) == 0) {
            int move = index;
            while (move + 1 < state->filter_count) {
                state->filters[move] = state->filters[move + 1];
                move += 1;
            }
            state->filter_count -= 1;
            return;
        }
        index += 1;
    }
}

int *gen_grid(int width, int height, long long seed) {
    int total = width * height;
    int *grid = (int *)malloc(sizeof(int) * (size_t)total);
    if (grid == NULL) {
        return NULL;
    }
    long long lcg = seed % (LCG_MOD - 1) + 1;
    int step = 0;
    while (step < total) {
        lcg = (lcg * LCG_MUL) % LCG_MOD;
        grid[step] = (int)(lcg % 256);
        step += 1;
    }
    return grid;
}
