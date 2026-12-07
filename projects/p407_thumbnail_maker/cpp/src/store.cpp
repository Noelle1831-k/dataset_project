#include "app.hpp"

State newState() {
    State state;
    return state;
}

int findIndex(const State &state, const std::string &assetId) {
    for (size_t index = 0; index < state.assets.size(); ++index) {
        if (state.assets[index].id == assetId) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

Asset *getAsset(State &state, const std::string &assetId) {
    int index = findIndex(state, assetId);
    if (index < 0) {
        return nullptr;
    }
    return &state.assets[static_cast<size_t>(index)];
}

const Asset *getAsset(const State &state, const std::string &assetId) {
    int index = findIndex(state, assetId);
    if (index < 0) {
        return nullptr;
    }
    return &state.assets[static_cast<size_t>(index)];
}

bool hasCapacity(const State &state) {
    return static_cast<int>(state.assets.size()) < MAX_ASSETS;
}

Asset buildAsset(const std::string &assetId, int width, int height, const Color &color) {
    Asset asset;
    asset.id = assetId;
    asset.width = width;
    asset.height = height;
    asset.bg = color;
    asset.filters = 0;
    asset.last_format = "none";
    asset.exports = 0;
    return asset;
}

Layer buildLayer(const std::string &kind, int x, int y, int w, int h, const Color &color,
                 const std::string &label) {
    Layer layer;
    layer.kind = kind;
    layer.x = x;
    layer.y = y;
    layer.w = w;
    layer.h = h;
    layer.color = color;
    layer.label = label;
    return layer;
}

State cloneState(const State &state) {
    State copy;
    copy.assets = state.assets;
    return copy;
}

void restoreState(State &state, const State &snapshot) {
    state.assets = snapshot.assets;
}

void removeAssetAt(State &state, int index) {
    if (index < 0 || index >= static_cast<int>(state.assets.size())) {
        return;
    }
    state.assets.erase(state.assets.begin() + index);
}
