#include "app.h"

static const char *const FILTER_NAMES[4] = {"INVERT", "BLUR", "POSTER", "EDGE"};
static const char *const PALETTE_NAMES[4] = {"MONO", "SEPIA", "COOL", "WARM"};

int neighbor_avg(const int *pixels, int w, int h, int x, int y, int radius) {
    int total = 0;
    int count = 0;
    int dy = 0;
    int dx = 0;
    for (dy = -radius; dy <= radius; dy += 1) {
        int ny = y + dy;
        if (ny < 0 || ny >= h) {
            continue;
        }
        for (dx = -radius; dx <= radius; dx += 1) {
            int nx = x + dx;
            if (nx < 0 || nx >= w) {
                continue;
            }
            total += pixels[ny * w + nx];
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

void filter_targets(const Layer *layer, const char *kind, int strength, int *targets) {
    const int *pixels = layer->pixels;
    int w = layer->w;
    int h = layer->h;
    int index = 0;
    if (strcmp(kind, "INVERT") == 0) {
        for (index = 0; index < w * h; index += 1) {
            targets[index] = 255 - pixels[index];
        }
    } else if (strcmp(kind, "POSTER") == 0) {
        int levels = 2 + layer->texture / 2000;
        for (index = 0; index < w * h; index += 1) {
            int bucket = pixels[index] * levels / 256;
            targets[index] = trunc_div(bucket * 255, levels - 1);
        }
    } else if (strcmp(kind, "EDGE") == 0) {
        int y = 0;
        for (y = 0; y < h; y += 1) {
            int row = y * w;
            int x = 0;
            for (x = 0; x < w; x += 1) {
                int center = pixels[row + x] * 4;
                int total = 0;
                int diff = 0;
                total += y > 0 ? pixels[row - w + x] : pixels[row + x];
                total += y + 1 < h ? pixels[row + w + x] : pixels[row + x];
                total += x > 0 ? pixels[row + x - 1] : pixels[row + x];
                total += x + 1 < w ? pixels[row + x + 1] : pixels[row + x];
                diff = center > total ? center - total : total - center;
                targets[row + x] = clamp_int(diff, 0, 255);
            }
        }
    } else {
        int radius = 1 + strength / 4000;
        int y = 0;
        for (y = 0; y < h; y += 1) {
            int x = 0;
            for (x = 0; x < w; x += 1) {
                targets[y * w + x] = neighbor_avg(pixels, w, h, x, y, radius);
            }
        }
    }
}

void handle_create(Store *store, char *args[], int argc, OutBuf *out) {
    int width = 0;
    int height = 0;
    int base = 0;
    int texture = 0;
    int stroke = 0;
    const char *code = NULL;
    Layer temp;
    if (argc != 6) {
        out_err(out, "ARGS");
        return;
    }
    if (!is_valid_id(args[0])) {
        out_err(out, "SYNTAX");
        return;
    }
    if (store_find(store, args[0]) != NULL) {
        out_err(out, "ID_EXISTS");
        return;
    }
    if (store_size(store) >= MAX_LAYERS) {
        out_err(out, "LIMIT");
        return;
    }
    code = parse_in_range(args[1], 1, MAX_DIM, &width);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    code = parse_in_range(args[2], 1, MAX_DIM, &height);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    if (width * height > MAX_PIXELS) {
        out_err(out, "RANGE");
        return;
    }
    code = parse_in_range(args[3], 0, 255, &base);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    code = parse_in_range(args[4], 0, 10000, &texture);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    code = parse_in_range(args[5], 1, 32, &stroke);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    store_record(store, "absent", args[0], NULL);
    layer_init(&temp, args[0], width, height, base, texture, stroke);
    store_insert(store, &temp);
    out_addf(out, "OK CREATE %s", args[0]);
}

void handle_set(Store *store, char *args[], int argc, OutBuf *out) {
    int x = 0;
    int y = 0;
    int color = 0;
    const char *code = NULL;
    Layer *layer = NULL;
    if (argc != 4) {
        out_err(out, "ARGS");
        return;
    }
    layer = store_find(store, args[0]);
    if (layer == NULL) {
        out_err(out, "ID");
        return;
    }
    code = parse_in_range(args[1], 0, layer->w - 1, &x);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    code = parse_in_range(args[2], 0, layer->h - 1, &y);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    code = parse_in_range(args[3], 0, 255, &color);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    store_record(store, "layer", layer->lid, layer);
    layer->pixels[y * layer->w + x] = color;
    layer->edits += 1;
    out_addf(out, "OK SET %s", layer->lid);
}

void handle_filter(Store *store, char *args[], int argc, OutBuf *out) {
    int strength = 0;
    int index = 0;
    const char *code = NULL;
    const char *kind = NULL;
    Layer *layer = NULL;
    int targets[MAX_PIXELS];
    if (argc != 3) {
        out_err(out, "ARGS");
        return;
    }
    layer = store_find(store, args[0]);
    if (layer == NULL) {
        out_err(out, "ID");
        return;
    }
    kind = match_enum(args[1], FILTER_NAMES, 4);
    if (kind == NULL) {
        out_err(out, "VALUE");
        return;
    }
    code = parse_in_range(args[2], 0, 10000, &strength);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    store_record(store, "layer", layer->lid, layer);
    filter_targets(layer, kind, strength, targets);
    for (index = 0; index < layer->w * layer->h; index += 1) {
        int current = layer->pixels[index];
        int blended = current + trunc_div((targets[index] - current) * strength, 10000);
        layer->pixels[index] = clamp_int(blended, 0, 255);
    }
    layer->texture = clamp_int(layer->texture + strength / 200, 0, 10000);
    layer->edits += 1;
    out_addf(out, "OK FILTER %s %s", layer->lid, kind);
}

void handle_palette(Store *store, char *args[], int argc, OutBuf *out) {
    int index = 0;
    const char *name = NULL;
    Layer *layer = NULL;
    if (argc != 2) {
        out_err(out, "ARGS");
        return;
    }
    layer = store_find(store, args[0]);
    if (layer == NULL) {
        out_err(out, "ID");
        return;
    }
    name = match_enum(args[1], PALETTE_NAMES, 4);
    if (name == NULL) {
        out_err(out, "VALUE");
        return;
    }
    store_record(store, "layer", layer->lid, layer);
    strncpy(layer->palette, name, sizeof(layer->palette) - 1);
    layer->palette[sizeof(layer->palette) - 1] = '\0';
    for (index = 0; index < layer->w * layer->h; index += 1) {
        int value = layer->pixels[index];
        if (strcmp(name, "SEPIA") == 0) {
            layer->pixels[index] = clamp_int(value * 10 / 11 + 23, 0, 255);
        } else if (strcmp(name, "COOL") == 0) {
            layer->pixels[index] = clamp_int(value * 4 / 5, 0, 255);
        } else if (strcmp(name, "WARM") == 0) {
            layer->pixels[index] = clamp_int(value + (255 - value) / 4, 0, 255);
        }
    }
    out_addf(out, "OK PALETTE %s %s", layer->lid, name);
}

void handle_del(Store *store, char *args[], int argc, OutBuf *out) {
    char lid[MAX_ID_BUF];
    Layer *layer = NULL;
    if (argc != 1) {
        out_err(out, "ARGS");
        return;
    }
    layer = store_find(store, args[0]);
    if (layer == NULL) {
        out_err(out, "ID");
        return;
    }
    strncpy(lid, layer->lid, MAX_ID_BUF - 1);
    lid[MAX_ID_BUF - 1] = '\0';
    store_record(store, "layer", lid, layer);
    store_drop(store, lid);
    out_addf(out, "OK DEL %s %d", lid, store_size(store));
}
