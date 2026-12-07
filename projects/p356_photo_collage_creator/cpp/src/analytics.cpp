#include "app.hpp"

static long long intersectionArea(const Tile &first, const Tile &second) {
    Rect a = footprint(first);
    Rect b = footprint(second);
    long long left = std::max(a.left, b.left);
    long long right = std::min(a.right, b.right);
    long long topValue = std::max(a.top, b.top);
    long long bottom = std::min(a.bottom, b.bottom);
    if (right <= left || bottom <= topValue) {
        return 0;
    }
    return (right - left) * (bottom - topValue);
}

static long long overlapTotal(const std::vector<Tile> &tiles) {
    long long total = 0;
    for (std::size_t index = 0; index < tiles.size(); index += 1) {
        for (std::size_t cursor = index + 1; cursor < tiles.size(); cursor += 1) {
            total += intersectionArea(tiles[index], tiles[cursor]);
        }
    }
    return total;
}

static long long medianArea(std::vector<long long> areas) {
    if (areas.empty()) {
        return 0;
    }
    std::sort(areas.begin(), areas.end());
    std::size_t middle = areas.size() / 2;
    if (areas.size() % 2 == 1) {
        return areas[middle];
    }
    return (areas[middle - 1] + areas[middle]) / 2;
}

std::string stats(Store &store) {
    std::vector<Tile> tiles = store.allTiles();
    std::vector<long long> areas;
    long long total = 0;
    for (std::size_t index = 0; index < tiles.size(); index += 1) {
        long long area = tileArea(tiles[index]);
        areas.push_back(area);
        total += area;
    }
    long long count = static_cast<long long>(tiles.size());
    long long canvasArea = 1LL * store.width * store.height;
    long long coverage = 0;
    if (canvasArea > 0) {
        coverage = total * 10000 / canvasArea;
    }
    long long overlap = overlapTotal(tiles);
    long long minX = 0;
    long long minY = 0;
    long long maxX = 0;
    long long maxY = 0;
    if (!tiles.empty()) {
        Rect first = footprint(tiles[0]);
        minX = first.left;
        minY = first.top;
        maxX = first.right;
        maxY = first.bottom;
        for (std::size_t index = 1; index < tiles.size(); index += 1) {
            Rect rect = footprint(tiles[index]);
            minX = std::min(minX, rect.left);
            minY = std::min(minY, rect.top);
            maxX = std::max(maxX, rect.right);
            maxY = std::max(maxY, rect.bottom);
        }
    }
    long long mean = count > 0 ? total / count : 0;
    long long median = medianArea(areas);
    std::string output = "STATS " + std::to_string(count) + " " +
                         std::to_string(total) + " " +
                         std::to_string(canvasArea) + " " +
                         std::to_string(coverage) + " " +
                         std::to_string(overlap) + " " +
                         std::to_string(minX) + " " + std::to_string(minY) +
                         " " + std::to_string(maxX) + " " +
                         std::to_string(maxY) + " " + std::to_string(mean) +
                         " " + std::to_string(median);
    return output;
}
