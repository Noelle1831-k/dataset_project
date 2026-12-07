#include "app.h"

static int noise_delta(int seed, int x, int y, int scale, int intensity) {
    uint32_t h = (uint32_t)seed * 1103515245u;
    h += (uint32_t)x * 73856093u;
    h += (uint32_t)y * 19349663u;
    h += (uint32_t)scale * 83492791u;
    h ^= (h >> 13);
    h *= 1274126177u;
    h ^= (h >> 16);
    uint32_t span = (uint32_t)(2 * intensity + 1);
    return (int)(h % span) - intensity;
}

static int blend_value(const char *mode, int base, int other, int alpha) {
    if (strcmp(mode, "mix") == 0) {
        return (base * (1000 - alpha) + other * alpha) / 1000;
    }
    if (strcmp(mode, "add") == 0) {
        return clamp_int(base + (other * alpha) / 1000, 0, 255);
    }
    if (strcmp(mode, "sub") == 0) {
        return clamp_int(base - (other * alpha) / 1000, 0, 255);
    }
    int product = (base * other) / 255;
    return (base * (1000 - alpha) + product * alpha) / 1000;
}

static bool known_mode(const char *mode) {
    return strcmp(mode, "mix") == 0 || strcmp(mode, "add") == 0 ||
        strcmp(mode, "sub") == 0 || strcmp(mode, "mul") == 0;
}

void do_layer(Store *store, History *history, char **args, int argc, char *out) {
    long long width = 0;
    long long height = 0;
    long long seed = 0;
    if (argc != 4) {
        set_err(out, "BADARGS");
        return;
    }
    bool okW = parse_uint(args[1], &width);
    bool okH = parse_uint(args[2], &height);
    bool okS = parse_uint(args[3], &seed);
    if (!valid_id(args[0]) || !okW || !okH || !okS) {
        set_err(out, "BADARGS");
        return;
    }
    if (!in_range(width, 1, 64) || !in_range(height, 1, 64)) {
        set_err(out, "RANGE");
        return;
    }
    if (!in_range(seed, 0, 999999)) {
        set_err(out, "RANGE");
        return;
    }
    if (store_find(store, args[0]) != NULL) {
        set_err(out, "EXISTS");
        return;
    }
    Layer fresh;
    layer_new(&fresh, args[0], (int)width, (int)height, (int)seed);
    store_add(store, &fresh);
    layer_free(&fresh);
    history_record(history, args[0], NULL);
    char field[48];
    set_ok(out, "LAYER");
    append_field(out, args[0]);
    snprintf(field, sizeof(field), "%lld", width);
    append_field(out, field);
    snprintf(field, sizeof(field), "%lld", height);
    append_field(out, field);
    snprintf(field, sizeof(field), "%lld", seed);
    append_field(out, field);
}

void do_set(Store *store, History *history, char **args, int argc, char *out) {
    long long x = 0;
    long long y = 0;
    long long value = 0;
    char field[48];
    if (argc != 4) {
        set_err(out, "BADARGS");
        return;
    }
    bool okX = parse_uint(args[1], &x);
    bool okY = parse_uint(args[2], &y);
    bool okV = parse_uint(args[3], &value);
    Layer *layer = store_find(store, args[0]);
    if (layer == NULL) {
        set_err(out, "NOENT");
        return;
    }
    if (!okX || !okY || !in_range(x, 0, layer->w - 1) || !in_range(y, 0, layer->h - 1)) {
        set_err(out, "RANGE");
        return;
    }
    if (!okV || !in_range(value, 0, 255)) {
        set_err(out, "RANGE");
        return;
    }
    history_record(history, layer->id, layer);
    layer_put(layer, (int)x, (int)y, (int)value);
    set_ok(out, "SET");
    append_field(out, args[0]);
    snprintf(field, sizeof(field), "%lld", x);
    append_field(out, field);
    snprintf(field, sizeof(field), "%lld", y);
    append_field(out, field);
    snprintf(field, sizeof(field), "%lld", value);
    append_field(out, field);
}

void do_fill(Store *store, History *history, char **args, int argc, char *out) {
    long long x = 0;
    long long y = 0;
    long long fw = 0;
    long long fh = 0;
    long long value = 0;
    char field[48];
    if (argc != 6) {
        set_err(out, "BADARGS");
        return;
    }
    bool okX = parse_uint(args[1], &x);
    bool okY = parse_uint(args[2], &y);
    bool okW = parse_uint(args[3], &fw);
    bool okH = parse_uint(args[4], &fh);
    bool okV = parse_uint(args[5], &value);
    Layer *layer = store_find(store, args[0]);
    if (layer == NULL) {
        set_err(out, "NOENT");
        return;
    }
    if (!okX || !okY || !in_range(x, 0, 63) || !in_range(y, 0, 63)) {
        set_err(out, "RANGE");
        return;
    }
    if (!okW || !okH || !in_range(fw, 1, 64) || !in_range(fh, 1, 64)) {
        set_err(out, "RANGE");
        return;
    }
    if (!okV || !in_range(value, 0, 255)) {
        set_err(out, "RANGE");
        return;
    }
    if (x >= layer->w || y >= layer->h) {
        set_err(out, "RANGE");
        return;
    }
    long long xEnd = x + fw;
    if (xEnd > layer->w) {
        xEnd = layer->w;
    }
    long long yEnd = y + fh;
    if (yEnd > layer->h) {
        yEnd = layer->h;
    }
    history_record(history, layer->id, layer);
    int changed = 0;
    for (long long row = y; row < yEnd; ++row) {
        for (long long col = x; col < xEnd; ++col) {
            layer_put(layer, (int)col, (int)row, (int)value);
            changed += 1;
        }
    }
    set_ok(out, "FILL");
    append_field(out, args[0]);
    snprintf(field, sizeof(field), "%d", changed);
    append_field(out, field);
}

void do_noise(Store *store, History *history, char **args, int argc, char *out) {
    long long scale = 0;
    long long intensity = 0;
    char field[48];
    if (argc != 3) {
        set_err(out, "BADARGS");
        return;
    }
    bool okScale = parse_uint(args[1], &scale);
    bool okIntensity = parse_uint(args[2], &intensity);
    Layer *layer = store_find(store, args[0]);
    if (layer == NULL) {
        set_err(out, "NOENT");
        return;
    }
    if (!okScale || !okIntensity || !in_range(scale, 1, 16) || !in_range(intensity, 0, 64)) {
        set_err(out, "RANGE");
        return;
    }
    history_record(history, layer->id, layer);
    int changed = 0;
    for (int row = 0; row < layer->h; ++row) {
        for (int col = 0; col < layer->w; ++col) {
            int delta = noise_delta(layer->seed, col, row, (int)scale, (int)intensity);
            int before = layer_get(layer, col, row);
            int after = clamp_int(before + delta, 0, 255);
            if (after != before) {
                changed += 1;
            }
            layer_put(layer, col, row, after);
        }
    }
    set_ok(out, "NOISE");
    append_field(out, args[0]);
    snprintf(field, sizeof(field), "%d", changed);
    append_field(out, field);
    snprintf(field, sizeof(field), "%d", checksum(layer));
    append_field(out, field);
}

void do_blend(Store *store, History *history, char **args, int argc, char *out) {
    long long alpha = 0;
    char field[48];
    if (argc != 4) {
        set_err(out, "BADARGS");
        return;
    }
    Layer *layer = store_find(store, args[0]);
    if (layer == NULL) {
        set_err(out, "NOENT");
        return;
    }
    if (!known_mode(args[1])) {
        set_err(out, "MODE");
        return;
    }
    Layer *other = store_find(store, args[2]);
    if (other == NULL) {
        set_err(out, "NOENT");
        return;
    }
    if (other->w != layer->w || other->h != layer->h) {
        set_err(out, "DIM");
        return;
    }
    if (!parse_uint(args[3], &alpha) || !in_range(alpha, 0, 1000)) {
        set_err(out, "RANGE");
        return;
    }
    history_record(history, layer->id, layer);
    size_t count = (size_t)layer->w * (size_t)layer->h;
    int *right = (int *)malloc(count * sizeof(int));
    if (right == NULL) {
        set_err(out, "RANGE");
        return;
    }
    memcpy(right, other->pixels, count * sizeof(int));
    for (size_t i = 0; i < count; ++i) {
        layer->pixels[i] = blend_value(args[1], layer->pixels[i], right[i], (int)alpha);
    }
    free(right);
    set_ok(out, "BLEND");
    append_field(out, args[0]);
    append_field(out, args[1]);
    snprintf(field, sizeof(field), "%lld", alpha);
    append_field(out, field);
    snprintf(field, sizeof(field), "%d", checksum(layer));
    append_field(out, field);
}

void do_tile(Store *store, History *history, char **args, int argc, char *out) {
    char field[48];
    if (argc != 1) {
        set_err(out, "BADARGS");
        return;
    }
    Layer *layer = store_find(store, args[0]);
    if (layer == NULL) {
        set_err(out, "NOENT");
        return;
    }
    history_record(history, layer->id, layer);
    size_t count = (size_t)layer->w * (size_t)layer->h;
    int *source = (int *)malloc(count * sizeof(int));
    if (source == NULL) {
        set_err(out, "RANGE");
        return;
    }
    memcpy(source, layer->pixels, count * sizeof(int));
    int changed = 0;
    for (int row = 0; row < layer->h; ++row) {
        int up = (row - 1 + layer->h) % layer->h;
        int down = (row + 1) % layer->h;
        for (int col = 0; col < layer->w; ++col) {
            int left = (col - 1 + layer->w) % layer->w;
            int right = (col + 1) % layer->w;
            size_t at = (size_t)row * (size_t)layer->w + (size_t)col;
            int acc = source[at] * 2;
            acc += source[(size_t)row * (size_t)layer->w + (size_t)left];
            acc += source[(size_t)row * (size_t)layer->w + (size_t)right];
            acc += source[(size_t)up * (size_t)layer->w + (size_t)col];
            acc += source[(size_t)down * (size_t)layer->w + (size_t)col];
            int fresh = acc / 6;
            if (fresh != source[at]) {
                changed += 1;
            }
            layer_put(layer, col, row, fresh);
        }
    }
    free(source);
    set_ok(out, "TILE");
    append_field(out, args[0]);
    snprintf(field, sizeof(field), "%d", changed);
    append_field(out, field);
    snprintf(field, sizeof(field), "%d", checksum(layer));
    append_field(out, field);
}
