#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

void Registry::reset(i64 next_cap) {
    cap = next_cap;
    tiles.clear();
    paths.clear();
    links = 0;
}

bool Registry::is_full() const {
    return static_cast<i64>(tiles.size()) >= cap;
}

Tile* Registry::find(i64 tid) {
    auto it = tiles.find(tid);
    if (it == tiles.end()) {
        return nullptr;
    }
    return &it->second;
}

void Registry::insert(const Tile& tile) {
    tiles[tile.tid] = tile;
}

Path* Registry::path_of(const Tile& tile) {
    if (tile.path == 0) {
        return nullptr;
    }
    return &paths[static_cast<size_t>(tile.path - 1)];
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.cap = cap;
    snap.links = links;
    snap.tiles.reserve(tiles.size());
    for (const auto& entry : tiles) {
        const Tile& tile = entry.second;
        snap.tiles.push_back(TileRow{tile.tid, tile.num, tile.x, tile.y, tile.path});
    }
    snap.paths.reserve(paths.size());
    for (const Path& path : paths) {
        PathRow row;
        row.head = path.head;
        row.gap = path.gap;
        row.score = path.score;
        for (const Tile& tile : path.tiles) {
            row.ids.push_back(tile.tid);
        }
        snap.paths.push_back(row);
    }
    return snap;
}

void Registry::restore(const Snapshot& snap) {
    cap = snap.cap;
    links = snap.links;
    tiles.clear();
    paths.clear();
    tiles.reserve(snap.tiles.size());
    for (const TileRow& row : snap.tiles) {
        Tile tile;
        tile.tid = row.tid;
        tile.num = row.num;
        tile.x = row.x;
        tile.y = row.y;
        tile.path = row.path;
        tiles[tile.tid] = tile;
    }
    paths.reserve(snap.paths.size());
    for (const PathRow& row : snap.paths) {
        Path chain;
        chain.head = row.head;
        chain.gap = row.gap;
        chain.score = row.score;
        chain.tiles.reserve(row.ids.size());
        for (i64 id : row.ids) {
            chain.tiles.push_back(tiles.at(id));
        }
        paths.push_back(chain);
    }
}

}  // namespace engine
