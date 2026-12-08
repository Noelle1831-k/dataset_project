#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool compareHits(const Hit& left, const Hit& right) {
    if (left.dist != right.dist) {
        return left.dist < right.dist;
    }
    return left.tid < right.tid;
}

bool insideWindow(const Tile& tile, const array<int, 6>& bounds) {
    return tile.r >= bounds[0] && tile.r <= bounds[3] &&
           tile.g >= bounds[1] && tile.g <= bounds[4] &&
           tile.b >= bounds[2] && tile.b <= bounds[5];
}

}  // namespace

vector<Hit> filterTiles(const Registry& registry,
                        const array<int, 6>& bounds, int top) {
    const array<int, 3> center{{(bounds[0] + bounds[3]) / 2,
                                (bounds[1] + bounds[4]) / 2,
                                (bounds[2] + bounds[5]) / 2}};
    vector<Hit> hits;
    const vector<string> ids = registry.tileIds();
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Tile* tile = registry.tile(ids[i]);
        if (tile == nullptr || !insideWindow(*tile, bounds)) {
            continue;
        }
        Hit hit;
        hit.dist = abs(tile->r - center[0]) + abs(tile->g - center[1]) +
                   abs(tile->b - center[2]);
        hit.tid = ids[i];
        hit.stock = tile->stock;
        hits.push_back(hit);
    }
    sort(hits.begin(), hits.end(), compareHits);
    if (static_cast<int>(hits.size()) > top) {
        hits.resize(static_cast<size_t>(top));
    }
    return hits;
}

}  // namespace engine
