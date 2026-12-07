#include "app.hpp"

namespace tg {

static const char *MODES[4] = {"mix", "add", "sub", "mul"};

int noiseDelta(int seed, int x, int y, int scale, int intensity) {
    std::uint32_t h = static_cast<std::uint32_t>(seed) * 1103515245u;
    h += static_cast<std::uint32_t>(x) * 73856093u;
    h += static_cast<std::uint32_t>(y) * 19349663u;
    h += static_cast<std::uint32_t>(scale) * 83492791u;
    h ^= (h >> 13);
    h *= 1274126177u;
    h ^= (h >> 16);
    std::uint32_t span = static_cast<std::uint32_t>(2 * intensity + 1);
    return static_cast<int>(h % span) - intensity;
}

int blendValue(const std::string &mode, int base, int other, int alpha) {
    if (mode == "mix") {
        return (base * (1000 - alpha) + other * alpha) / 1000;
    }
    if (mode == "add") {
        return clampInt(base + (other * alpha) / 1000, 0, 255);
    }
    if (mode == "sub") {
        return clampInt(base - (other * alpha) / 1000, 0, 255);
    }
    int product = (base * other) / 255;
    return (base * (1000 - alpha) + product * alpha) / 1000;
}

std::string doLayer(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return err("BADARGS");
    }
    const std::string &lid = args[0];
    long long width = 0;
    long long height = 0;
    long long seed = 0;
    bool okW = parseUint(args[1], width);
    bool okH = parseUint(args[2], height);
    bool okS = parseUint(args[3], seed);
    if (!validId(lid) || !okW || !okH || !okS) {
        return err("BADARGS");
    }
    if (!inRange(width, 1, MAX_DIM) || !inRange(height, 1, MAX_DIM)) {
        return err("RANGE");
    }
    if (!inRange(seed, 0, 999999)) {
        return err("RANGE");
    }
    if (store.has(lid)) {
        return err("EXISTS");
    }
    store.add(Layer(lid, static_cast<int>(width), static_cast<int>(height), static_cast<int>(seed)));
    history.record(lid, NULL);
    std::vector<std::string> parts;
    parts.push_back(lid);
    parts.push_back(std::to_string(width));
    parts.push_back(std::to_string(height));
    parts.push_back(std::to_string(seed));
    return okLine("LAYER", parts);
}

std::string doSet(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return err("BADARGS");
    }
    long long x = 0;
    long long y = 0;
    long long value = 0;
    bool okX = parseUint(args[1], x);
    bool okY = parseUint(args[2], y);
    bool okV = parseUint(args[3], value);
    Layer *layer = store.get(args[0]);
    if (layer == NULL) {
        return err("NOENT");
    }
    if (!okX || !okY || !inRange(x, 0, layer->w - 1) || !inRange(y, 0, layer->h - 1)) {
        return err("RANGE");
    }
    if (!okV || !inRange(value, 0, 255)) {
        return err("RANGE");
    }
    history.record(layer->id, layer);
    layer->put(static_cast<int>(x), static_cast<int>(y), static_cast<int>(value));
    std::vector<std::string> parts;
    parts.push_back(args[0]);
    parts.push_back(std::to_string(x));
    parts.push_back(std::to_string(y));
    parts.push_back(std::to_string(value));
    return okLine("SET", parts);
}

std::string doFill(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return err("BADARGS");
    }
    long long x = 0;
    long long y = 0;
    long long fw = 0;
    long long fh = 0;
    long long value = 0;
    bool okX = parseUint(args[1], x);
    bool okY = parseUint(args[2], y);
    bool okW = parseUint(args[3], fw);
    bool okH = parseUint(args[4], fh);
    bool okV = parseUint(args[5], value);
    Layer *layer = store.get(args[0]);
    if (layer == NULL) {
        return err("NOENT");
    }
    if (!okX || !okY || !inRange(x, 0, 63) || !inRange(y, 0, 63)) {
        return err("RANGE");
    }
    if (!okW || !okH || !inRange(fw, 1, 64) || !inRange(fh, 1, 64)) {
        return err("RANGE");
    }
    if (!okV || !inRange(value, 0, 255)) {
        return err("RANGE");
    }
    if (x >= layer->w || y >= layer->h) {
        return err("RANGE");
    }
    long long xEnd = x + fw;
    if (xEnd > layer->w) {
        xEnd = layer->w;
    }
    long long yEnd = y + fh;
    if (yEnd > layer->h) {
        yEnd = layer->h;
    }
    history.record(layer->id, layer);
    int changed = 0;
    for (long long row = y; row < yEnd; ++row) {
        for (long long col = x; col < xEnd; ++col) {
            layer->put(static_cast<int>(col), static_cast<int>(row), static_cast<int>(value));
            changed += 1;
        }
    }
    std::vector<std::string> parts;
    parts.push_back(args[0]);
    parts.push_back(std::to_string(changed));
    return okLine("FILL", parts);
}

std::string doNoise(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return err("BADARGS");
    }
    long long scale = 0;
    long long intensity = 0;
    bool okScale = parseUint(args[1], scale);
    bool okIntensity = parseUint(args[2], intensity);
    Layer *layer = store.get(args[0]);
    if (layer == NULL) {
        return err("NOENT");
    }
    if (!okScale || !okIntensity || !inRange(scale, 1, 16) || !inRange(intensity, 0, 64)) {
        return err("RANGE");
    }
    history.record(layer->id, layer);
    int changed = 0;
    for (int row = 0; row < layer->h; ++row) {
        for (int col = 0; col < layer->w; ++col) {
            int delta = noiseDelta(layer->seed, col, row, static_cast<int>(scale), static_cast<int>(intensity));
            int before = layer->get(col, row);
            int after = clampInt(before + delta, 0, 255);
            if (after != before) {
                changed += 1;
            }
            layer->put(col, row, after);
        }
    }
    std::vector<std::string> parts;
    parts.push_back(args[0]);
    parts.push_back(std::to_string(changed));
    parts.push_back(std::to_string(checksum(*layer)));
    return okLine("NOISE", parts);
}

std::string doBlend(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return err("BADARGS");
    }
    const std::string &mode = args[1];
    Layer *layer = store.get(args[0]);
    if (layer == NULL) {
        return err("NOENT");
    }
    bool known = false;
    for (int i = 0; i < 4; ++i) {
        if (mode == MODES[i]) {
            known = true;
        }
    }
    if (!known) {
        return err("MODE");
    }
    Layer *other = store.get(args[2]);
    if (other == NULL) {
        return err("NOENT");
    }
    if (other->w != layer->w || other->h != layer->h) {
        return err("DIM");
    }
    long long alpha = 0;
    if (!parseUint(args[3], alpha) || !inRange(alpha, 0, 1000)) {
        return err("RANGE");
    }
    history.record(layer->id, layer);
    std::vector<int> right = other->pixels;
    for (std::size_t i = 0; i < layer->pixels.size(); ++i) {
        layer->pixels[i] = blendValue(mode, layer->pixels[i], right[i], static_cast<int>(alpha));
    }
    std::vector<std::string> parts;
    parts.push_back(args[0]);
    parts.push_back(mode);
    parts.push_back(std::to_string(alpha));
    parts.push_back(std::to_string(checksum(*layer)));
    return okLine("BLEND", parts);
}

std::string doTile(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return err("BADARGS");
    }
    Layer *layer = store.get(args[0]);
    if (layer == NULL) {
        return err("NOENT");
    }
    history.record(layer->id, layer);
    std::vector<int> source = layer->pixels;
    int changed = 0;
    for (int row = 0; row < layer->h; ++row) {
        int up = (row - 1 + layer->h) % layer->h;
        int down = (row + 1) % layer->h;
        for (int col = 0; col < layer->w; ++col) {
            int left = (col - 1 + layer->w) % layer->w;
            int right = (col + 1) % layer->w;
            int acc = source[static_cast<std::size_t>(row) * layer->w + col] * 2;
            acc += source[static_cast<std::size_t>(row) * layer->w + left];
            acc += source[static_cast<std::size_t>(row) * layer->w + right];
            acc += source[static_cast<std::size_t>(up) * layer->w + col];
            acc += source[static_cast<std::size_t>(down) * layer->w + col];
            int fresh = acc / 6;
            if (fresh != source[static_cast<std::size_t>(row) * layer->w + col]) {
                changed += 1;
            }
            layer->put(col, row, fresh);
        }
    }
    std::vector<std::string> parts;
    parts.push_back(args[0]);
    parts.push_back(std::to_string(changed));
    parts.push_back(std::to_string(checksum(*layer)));
    return okLine("TILE", parts);
}

}
