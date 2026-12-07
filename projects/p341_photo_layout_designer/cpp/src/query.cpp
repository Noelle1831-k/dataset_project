// Listing, point hit-testing and range scans over the tile store.

#include "app.hpp"

#include <algorithm>

using namespace std;

namespace app {

static string format_tile(const Tile &tile) {
    string line = "TILE " + tile.tid;
    line += " " + to_string(tile.x) + " " + to_string(tile.y);
    line += " " + to_string(tile.w) + " " + to_string(tile.h);
    line += " " + to_string(tile.z) + " " + to_string(tile.border);
    line += " " + to_string(tile.tone);
    return line;
}

vector<string> query_list(const Store &st) {
    vector<string> lines;
    lines.push_back("LIST " + to_string(store_count(st)));
    vector<Tile> tiles = store_sorted_list(st);
    for (size_t i = 0; i < tiles.size(); i += 1) {
        lines.push_back(format_tile(tiles[i]));
    }
    return lines;
}

bool query_contains(const Tile &tile, long long px, long long py) {
    if (px < tile.x || py < tile.y) {
        return false;
    }
    if (px >= static_cast<long long>(tile.x) + tile.w) {
        return false;
    }
    if (py >= static_cast<long long>(tile.y) + tile.h) {
        return false;
    }
    return true;
}

static bool hit_less(const Tile &a, const Tile &b) {
    if (a.z != b.z) {
        return a.z > b.z;
    }
    return a.tid < b.tid;
}

string query_point(const Store &st, long long px, long long py) {
    vector<Tile> hits;
    vector<Tile> tiles = store_all(st);
    for (size_t i = 0; i < tiles.size(); i += 1) {
        if (query_contains(tiles[i], px, py)) {
            hits.push_back(tiles[i]);
        }
    }
    stable_sort(hits.begin(), hits.end(), hit_less);
    string line = "HIT " + to_string(hits.size());
    for (size_t i = 0; i < hits.size(); i += 1) {
        line += " " + hits[i].tid;
    }
    return line;
}

vector<Tile> query_rect(const Store &st, long long x0, long long y0, long long x1,
                        long long y1) {
    vector<Tile> out;
    vector<Tile> tiles = store_all(st);
    for (size_t i = 0; i < tiles.size(); i += 1) {
        const Tile &tile = tiles[i];
        if (tile.x >= x0 && tile.x <= x1 && tile.y >= y0 && tile.y <= y1) {
            out.push_back(tile);
        }
    }
    stable_sort(out.begin(), out.end(), [](const Tile &a, const Tile &b) {
        if (a.z != b.z) {
            return a.z < b.z;
        }
        return a.tid < b.tid;
    });
    return out;
}

vector<Tile> query_prefix(const Store &st, const string &prefix) {
    vector<Tile> out;
    vector<Tile> tiles = store_sorted_list(st);
    for (size_t i = 0; i < tiles.size(); i += 1) {
        if (tiles[i].tid.compare(0, prefix.size(), prefix) == 0) {
            out.push_back(tiles[i]);
        }
    }
    return out;
}

}
