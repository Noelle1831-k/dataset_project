#include "app.hpp"

std::string reset(Store &store, History &history,
                  const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    std::vector<long long> values;
    if (!readValues(tokens, 1, 3, values)) {
        return "ERR ARG";
    }
    long long width = values[0];
    long long height = values[1];
    long long background = values[2];
    if (width < 1 || width > 100000) {
        return "ERR RANGE";
    }
    if (height < 1 || height > 100000) {
        return "ERR RANGE";
    }
    if (background < 0 || background > 16777215) {
        return "ERR RANGE";
    }
    history.clear();
    store.resetState(static_cast<int>(width), static_cast<int>(height),
                     static_cast<int>(background));
    return "OK RESET " + std::to_string(width) + " " +
           std::to_string(height) + " " + std::to_string(background);
}

std::string place(Store &store, History &history,
                  const std::vector<std::string> &tokens) {
    if (!store.hasCanvas()) {
        return "ERR NO_CANVAS";
    }
    if (tokens.size() != 8) {
        return "ERR ARG";
    }
    std::vector<long long> values;
    if (!readValues(tokens, 1, 7, values)) {
        return "ERR ARG";
    }
    long long tileId = values[0];
    long long x = values[1];
    long long y = values[2];
    long long width = values[3];
    long long height = values[4];
    long long rotation = values[5];
    long long border = values[6];
    if (tileId < 1 || tileId > 999999) {
        return "ERR RANGE";
    }
    if (x < 0 || x > 100000 || y < 0 || y > 100000) {
        return "ERR RANGE";
    }
    if (width < 1 || width > 20000 || height < 1 || height > 20000) {
        return "ERR RANGE";
    }
    if (rotation < 0 || rotation > 359 || rotation % 90 != 0) {
        return "ERR RANGE";
    }
    if (border < 0 || border > 64) {
        return "ERR RANGE";
    }
    Tile tile;
    tile.id = static_cast<int>(tileId);
    tile.x = static_cast<int>(x);
    tile.y = static_cast<int>(y);
    tile.w = static_cast<int>(width);
    tile.h = static_cast<int>(height);
    tile.rot = static_cast<int>(rotation);
    tile.border = static_cast<int>(border);
    long long outerWidth = 0;
    long long outerHeight = 0;
    effectiveSize(tile, outerWidth, outerHeight);
    if (x + outerWidth > store.width || y + outerHeight > store.height) {
        return "ERR BOUNDS";
    }
    Tile *previous = store.find(tile.id);
    if (previous == nullptr) {
        if (store.count() >= 256) {
            return "ERR CAPACITY";
        }
        history.recordPlaceNew(tile.id);
        store.insert(tile);
        return "OK PLACE " + std::to_string(tile.id) + " NEW";
    }
    history.recordPlaceUpdate(tile.id, *previous);
    store.replace(tile);
    return "OK PLACE " + std::to_string(tile.id) + " UPDATE";
}

std::string remove(Store &store, History &history,
                   const std::vector<std::string> &tokens) {
    if (!store.hasCanvas()) {
        return "ERR NO_CANVAS";
    }
    if (tokens.size() != 2) {
        return "ERR ARG";
    }
    long long rawId = 0;
    if (!parseInteger(tokens[1], rawId)) {
        return "ERR ARG";
    }
    if (rawId < 1 || rawId > 999999) {
        return "ERR RANGE";
    }
    Tile *tile = store.find(static_cast<int>(rawId));
    if (tile == nullptr) {
        return "ERR NOT_FOUND";
    }
    history.recordRemove(static_cast<int>(rawId), *tile);
    store.erase(static_cast<int>(rawId));
    return "OK REMOVE " + std::to_string(rawId);
}
