#include "app.hpp"

static std::string formatItem(const Tile &tile) {
    long long outerWidth = 0;
    long long outerHeight = 0;
    effectiveSize(tile, outerWidth, outerHeight);
    long long area = outerWidth * outerHeight;
    return "ITEM " + std::to_string(tile.id) + " " + std::to_string(tile.x) +
           " " + std::to_string(tile.y) + " " + std::to_string(tile.w) + " " +
           std::to_string(tile.h) + " " + std::to_string(tile.rot) + " " +
           std::to_string(tile.border) + " " + std::to_string(outerWidth) +
           " " + std::to_string(outerHeight) + " " + std::to_string(area);
}

static std::string showOne(Store &store,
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
    const Tile *tile = store.find(static_cast<int>(rawId));
    if (tile == nullptr) {
        return "ERR NOT_FOUND";
    }
    return formatItem(*tile);
}

static std::string showAll(Store &store,
                           const std::vector<std::string> &tokens) {
    if (!store.hasCanvas()) {
        return "ERR NO_CANVAS";
    }
    if (tokens.size() != 2 && tokens.size() != 3) {
        return "ERR ARG";
    }
    long long minimum = 0;
    if (tokens.size() == 3) {
        if (!parseInteger(tokens[2], minimum)) {
            return "ERR ARG";
        }
        if (minimum < 0 || minimum > 1000000000) {
            return "ERR RANGE";
        }
    }
    std::vector<Tile> selected;
    std::vector<Tile> tiles = store.allTiles();
    for (std::size_t index = 0; index < tiles.size(); index += 1) {
        long long area = tileArea(tiles[index]);
        if (area >= minimum) {
            selected.push_back(tiles[index]);
        }
    }
    std::string output = "LIST " + std::to_string(selected.size());
    for (std::size_t index = 0; index < selected.size(); index += 1) {
        output += "\n" + formatItem(selected[index]);
    }
    return output;
}

std::string show(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return "ERR ARG";
    }
    if (tokens[1] == "ALL") {
        return showAll(store, tokens);
    }
    return showOne(store, tokens);
}
