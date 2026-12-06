#include "app.h"

static bool grow_images(Store *state) {
    if (state->image_count < state->image_cap) {
        return true;
    }
    int next_cap = state->image_cap == 0 ? 8 : state->image_cap * 2;
    Image **next = (Image **)realloc(state->images, sizeof(Image *) * (size_t)next_cap);
    if (next == NULL) {
        return false;
    }
    state->images = next;
    state->image_cap = next_cap;
    return true;
}

Store *store_new(void) {
    Store *state = (Store *)calloc(1, sizeof(Store));
    if (state == NULL) {
        return NULL;
    }
    state->images = NULL;
    state->image_count = 0;
    state->image_cap = 0;
    state->history = NULL;
    state->history_count = 0;
    state->history_cap = 0;
    return state;
}

void store_free(Store *state) {
    if (state == NULL) {
        return;
    }
    for (int i = 0; i < state->image_count; i += 1) {
        free(state->images[i]->cells);
        free(state->images[i]);
    }
    free(state->images);
    for (int i = 0; i < state->history_count; i += 1) {
        free(state->history[i].indices);
        free(state->history[i].old_values);
    }
    free(state->history);
    free(state);
}

Image *find_image(Store *state, const char *ident) {
    for (int i = 0; i < state->image_count; i += 1) {
        if (strcmp(state->images[i]->ident, ident) == 0) {
            return state->images[i];
        }
    }
    return NULL;
}

bool has_image(Store *state, const char *ident) {
    return find_image(state, ident) != NULL;
}

Image *create_image(Store *state, const char *ident, int width, int height) {
    if (!grow_images(state)) {
        return NULL;
    }
    Image *image = (Image *)calloc(1, sizeof(Image));
    if (image == NULL) {
        return NULL;
    }
    size_t cells = (size_t)width * (size_t)height;
    image->cells = (int *)malloc(sizeof(int) * cells);
    if (image->cells == NULL) {
        free(image);
        return NULL;
    }
    for (size_t i = 0; i < cells; i += 1) {
        image->cells[i] = UNSET;
    }
    image->ident[0] = '\0';
    strncpy(image->ident, ident, sizeof(image->ident) - 1);
    image->width = width;
    image->height = height;
    state->images[state->image_count] = image;
    state->image_count += 1;
    return image;
}

void drop_image(Store *state, const char *ident) {
    for (int i = 0; i < state->image_count; i += 1) {
        if (strcmp(state->images[i]->ident, ident) == 0) {
            free(state->images[i]->cells);
            free(state->images[i]);
            for (int j = i; j + 1 < state->image_count; j += 1) {
                state->images[j] = state->images[j + 1];
            }
            state->image_count -= 1;
            return;
        }
    }
}

int cell_index(const Image *image, int x, int y) {
    return y * image->width + x;
}

bool in_bounds(const Image *image, int x, int y) {
    if (x < 0 || x >= image->width) {
        return false;
    }
    if (y < 0 || y >= image->height) {
        return false;
    }
    return true;
}

int filled_count(const Image *image) {
    int total = 0;
    for (int i = 0; i < image->width * image->height; i += 1) {
        if (image->cells[i] != UNSET) {
            total += 1;
        }
    }
    return total;
}

int *rect_cells(const Image *image, int x0, int y0, int x1, int y1, int *count_out) {
    int width = x1 - x0 + 1;
    int height = y1 - y0 + 1;
    int total = width * height;
    int *indices = (int *)malloc(sizeof(int) * (size_t)total);
    if (indices == NULL) {
        *count_out = 0;
        return NULL;
    }
    int pos = 0;
    for (int y = y0; y <= y1; y += 1) {
        for (int x = x0; x <= x1; x += 1) {
            indices[pos] = cell_index(image, x, y);
            pos += 1;
        }
    }
    *count_out = total;
    return indices;
}

bool valid_rect(const Image *image, int x0, int y0, int x1, int y1) {
    if (!in_bounds(image, x0, y0)) {
        return false;
    }
    if (!in_bounds(image, x1, y1)) {
        return false;
    }
    if (x0 > x1 || y0 > y1) {
        return false;
    }
    return true;
}
