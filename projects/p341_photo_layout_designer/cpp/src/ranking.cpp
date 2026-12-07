// Deterministic multi-key ranking and top-K selection.

#include "app.hpp"

#include <algorithm>

using namespace std;

namespace app {

long long rank_score(const Tile &tile) {
    long long area = static_cast<long long>(tile.w) * tile.h;
    return (area * (tile.tone + 1)) / 256;
}

static bool better_rank(const Tile &a, const Tile &b) {
    long long area_a = static_cast<long long>(a.w) * a.h;
    long long area_b = static_cast<long long>(b.w) * b.h;
    if (area_a != area_b) {
        return area_a > area_b;
    }
    if (a.tone != b.tone) {
        return a.tone > b.tone;
    }
    return a.tid < b.tid;
}

vector<Tile> rank_all(const Store &st) {
    vector<Tile> tiles = store_all(st);
    stable_sort(tiles.begin(), tiles.end(), better_rank);
    return tiles;
}

vector<Tile> rank_top(const Store &st, long long k) {
    vector<Tile> ordered = rank_all(st);
    vector<Tile> chosen;
    if (k <= 0) {
        return chosen;
    }
    long long limit = k;
    if (limit > static_cast<long long>(ordered.size())) {
        limit = static_cast<long long>(ordered.size());
    }
    for (long long i = 0; i < limit; i += 1) {
        chosen.push_back(ordered[static_cast<size_t>(i)]);
    }
    return chosen;
}

vector<string> rank_render(const Store &st, long long k) {
    vector<Tile> chosen = rank_top(st, k);
    vector<string> lines;
    lines.push_back("RANK " + to_string(chosen.size()));
    for (size_t i = 0; i < chosen.size(); i += 1) {
        const Tile &tile = chosen[i];
        long long area = static_cast<long long>(tile.w) * tile.h;
        string line = to_string(i + 1) + " " + tile.tid + " " + to_string(area);
        line += " " + to_string(rank_score(tile));
        lines.push_back(line);
    }
    return lines;
}

bool rank_best_tone(const Store &st, Tile &out) {
    vector<Tile> tiles = store_all(st);
    if (tiles.empty()) {
        return false;
    }
    Tile best = tiles[0];
    for (size_t i = 1; i < tiles.size(); i += 1) {
        const Tile &tile = tiles[i];
        if (tile.tone > best.tone) {
            best = tile;
        } else if (tile.tone == best.tone && tile.tid < best.tid) {
            best = tile;
        }
    }
    out = best;
    return true;
}

}
