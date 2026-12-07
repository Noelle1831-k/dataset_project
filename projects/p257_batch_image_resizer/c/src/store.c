#include "app.h"

static int channels_for(const char *fmt) {
    if (strcmp(fmt, "PNG") == 0) {
        return 4;
    }
    return 3;
}

static long long format_basis(const char *fmt) {
    if (strcmp(fmt, "PNG") == 0) {
        return 6000;
    }
    if (strcmp(fmt, "GIF") == 0) {
        return 5000;
    }
    return 3500;
}

static long long algo_basis(const char *algo) {
    if (strcmp(algo, "LANCZOS") == 0) {
        return 12500;
    }
    if (strcmp(algo, "BILINEAR") == 0) {
        return 11000;
    }
    return 10000;
}

State *state_create(void) {
    State *state = (State *)calloc(1, sizeof(State));
    return state;
}

void state_free(State *state) {
    free(state);
}

int table_find(const ImageTable *table, int image_id) {
    int low = 0;
    int high = table->count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        int current = table->items[middle].image_id;
        if (current == image_id) {
            return middle;
        }
        if (current < image_id) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

Image *table_at(ImageTable *table, int index) {
    return &table->items[index];
}

const Image *table_at_const(const ImageTable *table, int index) {
    return &table->items[index];
}

int table_insert(ImageTable *table, const Image *item) {
    int position = 0;
    if (table->count >= MAX_IMAGES) {
        return 0;
    }
    while (position < table->count &&
           table->items[position].image_id < item->image_id) {
        position += 1;
    }
    if (position < table->count) {
        memmove(&table->items[position + 1], &table->items[position],
                (size_t)(table->count - position) * sizeof(Image));
    }
    table->items[position] = *item;
    table->count += 1;
    return 1;
}

int table_remove(ImageTable *table, int index) {
    if (index < 0 || index >= table->count) {
        return 0;
    }
    if (index + 1 < table->count) {
        memmove(&table->items[index], &table->items[index + 1],
                (size_t)(table->count - index - 1) * sizeof(Image));
    }
    table->count -= 1;
    return 1;
}

void table_copy(ImageTable *dest, const ImageTable *source) {
    *dest = *source;
}

Image make_image(int image_id, const char *fmt, int src_w, int src_h,
                 int box_w, int box_h, int out_w, int out_h) {
    Image item;
    memset(&item, 0, sizeof(item));
    item.image_id = image_id;
    snprintf(item.fmt, sizeof(item.fmt), "%s", fmt);
    item.src_w = src_w;
    item.src_h = src_h;
    item.box_w = box_w;
    item.box_h = box_h;
    snprintf(item.mode, sizeof(item.mode), "FIT");
    snprintf(item.algo, sizeof(item.algo), "BILINEAR");
    snprintf(item.status, sizeof(item.status), "PENDING");
    item.out_w = out_w;
    item.out_h = out_h;
    item.out_bytes = 0;
    item.saved = 0;
    return item;
}

long long image_source_bytes(const Image *item) {
    long long pixels = (long long)item->src_w * item->src_h;
    return pixels * channels_for(item->fmt);
}

long long image_estimate_bytes(const Image *item) {
    long long pixels = (long long)item->out_w * item->out_h;
    long long value = pixels * channels_for(item->fmt);
    value = value * format_basis(item->fmt);
    value = value * algo_basis(item->algo);
    value /= 100000000LL;
    if (value < 1) {
        value = 1;
    }
    return value;
}
