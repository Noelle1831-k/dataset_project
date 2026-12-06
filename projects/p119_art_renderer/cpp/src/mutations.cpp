#include "app.hpp"

static const char *FILTER_NAMES[] = {"INVERT", "BLUR", "POSTER", "EDGE"};
static const char *PALETTE_NAMES[] = {"MONO", "SEPIA", "COOL", "WARM"};

static std::vector<std::string> filter_list() {
    std::vector<std::string> names;
    for (int index = 0; index < 4; index += 1) {
        names.push_back(FILTER_NAMES[index]);
    }
    return names;
}

static std::vector<std::string> palette_list() {
    std::vector<std::string> names;
    for (int index = 0; index < 4; index += 1) {
        names.push_back(PALETTE_NAMES[index]);
    }
    return names;
}

int neighbor_avg(const std::vector<int> &pixels, int w, int h, int x, int y, int radius) {
    int total = 0;
    int count = 0;
    for (int dy = -radius; dy <= radius; dy += 1) {
        int ny = y + dy;
        if (ny < 0 || ny >= h) {
            continue;
        }
        for (int dx = -radius; dx <= radius; dx += 1) {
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

std::vector<int> filter_targets(const Layer &layer, const std::string &kind, int strength) {
    std::vector<int> targets;
    const std::vector<int> &pixels = layer.pixels;
    int w = layer.w;
    int h = layer.h;
    if (kind == "INVERT") {
        for (size_t index = 0; index < pixels.size(); index += 1) {
            targets.push_back(255 - pixels[index]);
        }
    } else if (kind == "POSTER") {
        int levels = 2 + layer.texture / 2000;
        for (size_t index = 0; index < pixels.size(); index += 1) {
            int bucket = pixels[index] * levels / 256;
            targets.push_back(trunc_div(bucket * 255, levels - 1));
        }
    } else if (kind == "EDGE") {
        for (int y = 0; y < h; y += 1) {
            int row = y * w;
            for (int x = 0; x < w; x += 1) {
                int center = pixels[row + x] * 4;
                int total = 0;
                total += y > 0 ? pixels[row - w + x] : pixels[row + x];
                total += y + 1 < h ? pixels[row + w + x] : pixels[row + x];
                total += x > 0 ? pixels[row + x - 1] : pixels[row + x];
                total += x + 1 < w ? pixels[row + x + 1] : pixels[row + x];
                int diff = center > total ? center - total : total - center;
                targets.push_back(clamp_int(diff, 0, 255));
            }
        }
    } else {
        int radius = 1 + strength / 4000;
        for (int y = 0; y < h; y += 1) {
            for (int x = 0; x < w; x += 1) {
                targets.push_back(neighbor_avg(pixels, w, h, x, y, radius));
            }
        }
    }
    return targets;
}

std::string handle_create(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR ARGS";
    }
    const std::string &lid = args[0];
    if (!is_valid_id(lid)) {
        return "ERR SYNTAX";
    }
    if (store_get(store, lid) != NULL) {
        return "ERR ID_EXISTS";
    }
    if (store_size(store) >= MAX_LAYERS) {
        return "ERR LIMIT";
    }
    std::string code;
    int width = 0;
    if (!parse_in_range(args[1], 1, MAX_DIM, width, code)) {
        return "ERR " + code;
    }
    int height = 0;
    if (!parse_in_range(args[2], 1, MAX_DIM, height, code)) {
        return "ERR " + code;
    }
    if (width * height > MAX_PIXELS) {
        return "ERR RANGE";
    }
    int base = 0;
    if (!parse_in_range(args[3], 0, 255, base, code)) {
        return "ERR " + code;
    }
    int texture = 0;
    if (!parse_in_range(args[4], 0, 10000, texture, code)) {
        return "ERR " + code;
    }
    int stroke = 0;
    if (!parse_in_range(args[5], 1, 32, stroke, code)) {
        return "ERR " + code;
    }
    store_record(store, "absent", lid, NULL);
    store_insert(store, make_layer(lid, width, height, base, texture, stroke));
    return "OK CREATE " + lid;
}

std::string handle_set(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    Layer *layer = store_get(store, args[0]);
    if (layer == NULL) {
        return "ERR ID";
    }
    std::string code;
    int x = 0;
    if (!parse_in_range(args[1], 0, layer->w - 1, x, code)) {
        return "ERR " + code;
    }
    int y = 0;
    if (!parse_in_range(args[2], 0, layer->h - 1, y, code)) {
        return "ERR " + code;
    }
    int color = 0;
    if (!parse_in_range(args[3], 0, 255, color, code)) {
        return "ERR " + code;
    }
    store_record(store, "layer", layer->lid, layer);
    layer->pixels[y * layer->w + x] = color;
    layer->edits += 1;
    return "OK SET " + layer->lid;
}

std::string handle_filter(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    Layer *layer = store_get(store, args[0]);
    if (layer == NULL) {
        return "ERR ID";
    }
    std::string kind = match_enum(args[1], filter_list());
    if (kind.empty()) {
        return "ERR VALUE";
    }
    std::string code;
    int strength = 0;
    if (!parse_in_range(args[2], 0, 10000, strength, code)) {
        return "ERR " + code;
    }
    store_record(store, "layer", layer->lid, layer);
    std::vector<int> targets = filter_targets(*layer, kind, strength);
    for (size_t index = 0; index < targets.size(); index += 1) {
        int current = layer->pixels[index];
        int blended = current + trunc_div((targets[index] - current) * strength, 10000);
        layer->pixels[index] = clamp_int(blended, 0, 255);
    }
    layer->texture = clamp_int(layer->texture + strength / 200, 0, 10000);
    layer->edits += 1;
    return "OK FILTER " + layer->lid + " " + kind;
}

std::string handle_palette(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    Layer *layer = store_get(store, args[0]);
    if (layer == NULL) {
        return "ERR ID";
    }
    std::string name = match_enum(args[1], palette_list());
    if (name.empty()) {
        return "ERR VALUE";
    }
    store_record(store, "layer", layer->lid, layer);
    layer->palette = name;
    for (size_t index = 0; index < layer->pixels.size(); index += 1) {
        int value = layer->pixels[index];
        if (name == "SEPIA") {
            layer->pixels[index] = clamp_int(value * 10 / 11 + 23, 0, 255);
        } else if (name == "COOL") {
            layer->pixels[index] = clamp_int(value * 4 / 5, 0, 255);
        } else if (name == "WARM") {
            layer->pixels[index] = clamp_int(value + (255 - value) / 4, 0, 255);
        }
    }
    return "OK PALETTE " + layer->lid + " " + name;
}

std::string handle_del(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    Layer *layer = store_get(store, args[0]);
    if (layer == NULL) {
        return "ERR ID";
    }
    std::string lid = layer->lid;
    store_record(store, "layer", lid, layer);
    store_drop(store, lid);
    return "OK DEL " + lid + " " + std::to_string(store_size(store));
}
