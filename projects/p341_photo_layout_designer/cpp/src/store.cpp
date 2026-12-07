// Tile store: entity container, id map and canvas state.

#include "app.hpp"

#include <algorithm>

using namespace std;

namespace app {

int tile_area(const Tile &tile) {
    return tile.w * tile.h;
}

int tile_outer_area(const Tile &tile) {
    return (tile.w + 2 * tile.border) * (tile.h + 2 * tile.border);
}

void store_init(Store &st) {
    st.cw = 1200;
    st.ch = 800;
    st.tiles.clear();
    st.order.clear();
}

int store_count(const Store &st) {
    return static_cast<int>(st.order.size());
}

const Tile *store_find(const Store &st, const string &tid) {
    for (size_t i = 0; i < st.tiles.size(); i += 1) {
        if (st.tiles[i].tid == tid) {
            return &st.tiles[i];
        }
    }
    return NULL;
}

bool store_has(const Store &st, const string &tid) {
    return store_find(st, tid) != NULL;
}

Tile *store_get(Store &st, const string &tid) {
    for (size_t i = 0; i < st.tiles.size(); i += 1) {
        if (st.tiles[i].tid == tid) {
            return &st.tiles[i];
        }
    }
    return NULL;
}

void store_add(Store &st, const Tile &tile) {
    st.tiles.push_back(tile);
    st.order.push_back(tile.tid);
}

void store_drop(Store &st, const string &tid) {
    for (size_t i = 0; i < st.tiles.size(); i += 1) {
        if (st.tiles[i].tid == tid) {
            st.tiles.erase(st.tiles.begin() + static_cast<long>(i));
            break;
        }
    }
    vector<string> keep;
    for (size_t i = 0; i < st.order.size(); i += 1) {
        if (st.order[i] != tid) {
            keep.push_back(st.order[i]);
        }
    }
    st.order = keep;
}

void store_put(Store &st, const Tile &tile) {
    Tile *slot = store_get(st, tile.tid);
    if (slot != NULL) {
        *slot = tile;
        return;
    }
    store_add(st, tile);
}

vector<Tile> store_all(const Store &st) {
    vector<Tile> out;
    for (size_t i = 0; i < st.order.size(); i += 1) {
        const Tile *tile = store_find(st, st.order[i]);
        if (tile != NULL) {
            out.push_back(*tile);
        }
    }
    return out;
}

static bool list_less(const Tile &a, const Tile &b) {
    if (a.z != b.z) {
        return a.z < b.z;
    }
    return a.tid < b.tid;
}

vector<Tile> store_sorted_list(const Store &st) {
    vector<Tile> tiles = store_all(st);
    stable_sort(tiles.begin(), tiles.end(), list_less);
    return tiles;
}

}
