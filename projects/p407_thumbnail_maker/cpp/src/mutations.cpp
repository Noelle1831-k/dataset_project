#include "app.hpp"

static int clampChannel(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

static Color applyTone(const Color &color, const std::string &name) {
    Color out;
    if (name == "grayscale") {
        int lum = (299 * color.r + 587 * color.g + 114 * color.b) / 1000;
        out.r = lum;
        out.g = lum;
        out.b = lum;
        return out;
    }
    if (name == "warm") {
        out.r = clampChannel(color.r + 20);
        out.g = clampChannel(color.g + 8);
        out.b = clampChannel(color.b - 16);
        return out;
    }
    if (name == "cool") {
        out.r = clampChannel(color.r - 12);
        out.g = clampChannel(color.g + 6);
        out.b = clampChannel(color.b + 20);
        return out;
    }
    if (name == "bright") {
        out.r = clampChannel(color.r + 18);
        out.g = clampChannel(color.g + 18);
        out.b = clampChannel(color.b + 18);
        return out;
    }
    if (name == "contrast") {
        int values[3] = {color.r, color.g, color.b};
        int shifted[3] = {0, 0, 0};
        for (int i = 0; i < 3; ++i) {
            int delta = values[i] - 128;
            if (delta >= 0) {
                shifted[i] = clampChannel(128 + (delta * 115) / 100);
            } else {
                shifted[i] = clampChannel(128 - ((-delta) * 115) / 100);
            }
        }
        out.r = shifted[0];
        out.g = shifted[1];
        out.b = shifted[2];
        return out;
    }
    out.r = clampChannel(color.r + 14);
    out.g = clampChannel(color.g - 6);
    out.b = clampChannel(color.b - 12);
    return out;
}

std::string cmdCreate(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return "ERR SYNTAX";
    }
    if (!validId(tokens[1])) {
        return "ERR ID";
    }
    bool okWidth = false;
    bool okHeight = false;
    int width = parseUint(tokens[2], 1, 256, okWidth);
    int height = parseUint(tokens[3], 1, 256, okHeight);
    if (!okWidth || !okHeight) {
        return "ERR RANGE";
    }
    Color color;
    if (!parseColor(tokens[4], color)) {
        return "ERR COLOR";
    }
    if (findIndex(state, tokens[1]) >= 0) {
        return "ERR DUP";
    }
    if (!hasCapacity(state)) {
        return "ERR LIMIT";
    }
    recordState(state);
    state.assets.push_back(buildAsset(tokens[1], width, height, color));
    return "CREATED " + tokens[1];
}

std::string cmdAdd(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 8 || tokens.size() > 9) {
        return "ERR SYNTAX";
    }
    Asset *asset = getAsset(state, tokens[1]);
    if (asset == nullptr) {
        return "ERR NOTFOUND";
    }
    std::string kind = parseKind(tokens[2]);
    if (kind.empty()) {
        return "ERR TYPE";
    }
    int coords[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        bool ok = false;
        coords[i] = parseUint(tokens[static_cast<size_t>(3 + i)], 0, 256, ok);
        if (!ok) {
            return "ERR RANGE";
        }
    }
    int x = coords[0];
    int y = coords[1];
    int w = coords[2];
    int h = coords[3];
    if (w < 1 || h < 1 || x + w > asset->width || y + h > asset->height) {
        return "ERR BOUNDS";
    }
    Color color;
    if (!parseColor(tokens[7], color)) {
        return "ERR COLOR";
    }
    std::string label = "";
    if (kind == "text") {
        if (tokens.size() != 9) {
            return "ERR SYNTAX";
        }
        if (!parseLabel(tokens[8], label)) {
            return "ERR SYNTAX";
        }
    } else if (tokens.size() == 9) {
        return "ERR SYNTAX";
    }
    if (static_cast<int>(asset->layers.size()) >= MAX_LAYERS) {
        return "ERR LIMIT";
    }
    recordState(state);
    int index = static_cast<int>(asset->layers.size());
    asset->layers.push_back(buildLayer(kind, x, y, w, h, color, label));
    return "ADDED " + asset->id + " " + std::to_string(index);
}

std::string cmdFilter(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    Asset *asset = getAsset(state, tokens[1]);
    if (asset == nullptr) {
        return "ERR NOTFOUND";
    }
    std::string name = parseFilter(tokens[2]);
    if (name.empty()) {
        return "ERR TYPE";
    }
    recordState(state);
    asset->bg = applyTone(asset->bg, name);
    for (Layer &layer : asset->layers) {
        layer.color = applyTone(layer.color, name);
    }
    asset->filters += 1;
    return "FILTERED " + asset->id + " " + name;
}

std::string cmdRemove(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2 || tokens.size() > 3) {
        return "ERR SYNTAX";
    }
    Asset *asset = getAsset(state, tokens[1]);
    if (asset == nullptr) {
        return "ERR NOTFOUND";
    }
    if (tokens.size() == 2) {
        std::string assetId = asset->id;
        recordState(state);
        removeAssetAt(state, findIndex(state, assetId));
        return "DROPPED " + assetId;
    }
    bool ok = false;
    int index = parseUint(tokens[2], 0, MAX_LAYERS - 1, ok);
    if (!ok) {
        return "ERR RANGE";
    }
    if (index >= static_cast<int>(asset->layers.size())) {
        return "ERR INDEX";
    }
    recordState(state);
    asset->layers.erase(asset->layers.begin() + index);
    return "REMOVED " + asset->id + " " + std::to_string(index);
}
