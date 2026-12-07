#include "app.hpp"

bool Store::hasCanvas() const {
    return active;
}

void Store::resetState(int newWidth, int newHeight, int newBackground) {
    active = true;
    width = newWidth;
    height = newHeight;
    background = newBackground;
    tiles.clear();
}

int Store::count() const {
    return static_cast<int>(tiles.size());
}

Tile *Store::find(int tileId) {
    for (std::size_t index = 0; index < tiles.size(); index += 1) {
        if (tiles[index].id == tileId) {
            return &tiles[index];
        }
    }
    return nullptr;
}

const Tile *Store::find(int tileId) const {
    for (std::size_t index = 0; index < tiles.size(); index += 1) {
        if (tiles[index].id == tileId) {
            return &tiles[index];
        }
    }
    return nullptr;
}

std::vector<Tile> Store::allTiles() const {
    std::vector<Tile> result = tiles;
    std::sort(result.begin(), result.end(),
              [](const Tile &a, const Tile &b) { return a.id < b.id; });
    return result;
}

bool Store::insert(const Tile &tile) {
    if (find(tile.id) != nullptr) {
        return false;
    }
    if (count() >= 256) {
        return false;
    }
    tiles.push_back(copyTile(tile));
    return true;
}

bool Store::replace(const Tile &tile) {
    Tile *target = find(tile.id);
    if (target == nullptr) {
        return false;
    }
    *target = copyTile(tile);
    return true;
}

bool Store::erase(int tileId) {
    for (std::size_t index = 0; index < tiles.size(); index += 1) {
        if (tiles[index].id == tileId) {
            tiles.erase(tiles.begin() + static_cast<std::ptrdiff_t>(index));
            return true;
        }
    }
    return false;
}

void effectiveSize(const Tile &tile, long long &outerWidth,
                   long long &outerHeight) {
    long long rotatedWidth = tile.w;
    long long rotatedHeight = tile.h;
    if (tile.rot % 180 != 0) {
        rotatedWidth = tile.h;
        rotatedHeight = tile.w;
    }
    outerWidth = rotatedWidth + 2LL * tile.border;
    outerHeight = rotatedHeight + 2LL * tile.border;
}

long long tileArea(const Tile &tile) {
    long long outerWidth = 0;
    long long outerHeight = 0;
    effectiveSize(tile, outerWidth, outerHeight);
    return outerWidth * outerHeight;
}

Rect footprint(const Tile &tile) {
    long long outerWidth = 0;
    long long outerHeight = 0;
    effectiveSize(tile, outerWidth, outerHeight);
    Rect rect;
    rect.left = tile.x;
    rect.top = tile.y;
    rect.right = tile.x + outerWidth;
    rect.bottom = tile.y + outerHeight;
    return rect;
}

Tile copyTile(const Tile &tile) {
    Tile result;
    result.id = tile.id;
    result.x = tile.x;
    result.y = tile.y;
    result.w = tile.w;
    result.h = tile.h;
    result.rot = tile.rot;
    result.border = tile.border;
    return result;
}
