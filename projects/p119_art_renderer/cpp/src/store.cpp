#include "app.hpp"

long long id_seed(const std::string &lid) {
    long long seed = 7;
    for (size_t index = 0; index < lid.size(); index += 1) {
        seed = (seed * 131 + static_cast<long long>(lid[index])) % SEED_MOD;
    }
    return seed;
}

std::vector<int> seed_pixels(const std::string &lid, int total, int base, int texture) {
    int amplitude = texture / 500;
    long long seed = id_seed(lid);
    std::vector<int> pixels;
    pixels.reserve(static_cast<size_t>(total));
    for (int index = 0; index < total; index += 1) {
        seed = (seed * SEED_MUL) % SEED_MOD;
        int wave = static_cast<int>(seed % 201) - 100;
        int delta = trunc_div(wave * amplitude, 100);
        pixels.push_back(clamp_int(base + delta, 0, 255));
    }
    return pixels;
}

Layer make_layer(const std::string &lid, int w, int h, int base, int texture, int stroke) {
    Layer layer;
    layer.lid = lid;
    layer.w = w;
    layer.h = h;
    layer.base = base;
    layer.texture = texture;
    layer.stroke = stroke;
    layer.edits = 0;
    layer.palette = "MONO";
    layer.pixels = seed_pixels(lid, w * h, base, texture);
    return layer;
}

Layer clone_layer(const Layer &layer) {
    Layer copy;
    copy.lid = layer.lid;
    copy.w = layer.w;
    copy.h = layer.h;
    copy.base = layer.base;
    copy.texture = layer.texture;
    copy.stroke = layer.stroke;
    copy.edits = layer.edits;
    copy.palette = layer.palette;
    copy.pixels = layer.pixels;
    return copy;
}

Layer *store_get(Store &store, const std::string &lid) {
    std::map<std::string, Layer>::iterator found = store.layers.find(lid);
    if (found == store.layers.end()) {
        return NULL;
    }
    return &found->second;
}

void store_insert(Store &store, const Layer &layer) {
    store.layers[layer.lid] = layer;
}

bool store_drop(Store &store, const std::string &lid) {
    return store.layers.erase(lid) > 0;
}

int store_size(const Store &store) {
    return static_cast<int>(store.layers.size());
}

void store_record(Store &store, const std::string &kind, const std::string &lid, const Layer *layer) {
    Snapshot entry;
    entry.kind = kind;
    entry.lid = lid;
    entry.present = layer != NULL;
    if (layer != NULL) {
        entry.layer = clone_layer(*layer);
    }
    store.history.push_back(entry);
    while (static_cast<int>(store.history.size()) > MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
}

void store_restore(Store &store, const std::string &lid, const Snapshot &entry) {
    if (!entry.present) {
        store_drop(store, lid);
        return;
    }
    store.layers[lid] = clone_layer(entry.layer);
}

int store_history_size(const Store &store) {
    return static_cast<int>(store.history.size());
}
