#include "common.h"

static int cmp_hit(const void *pa, const void *pb) {
    const Hit *left = (const Hit *)pa;
    const Hit *right = (const Hit *)pb;
    if (left->dist != right->dist) {
        return left->dist < right->dist ? -1 : 1;
    }
    return strcmp(left->tid, right->tid);
}

int srch_filter(const Registry *reg, const int bounds[6], int top, Hit *hits,
                int cap) {
    const Tile *tiles[MAX_TILES];
    const int count = reg_tile_ids(reg, tiles, MAX_TILES);
    const int center[3] = {(bounds[0] + bounds[3]) / 2,
                           (bounds[1] + bounds[4]) / 2,
                           (bounds[2] + bounds[5]) / 2};
    int found = 0;
    for (int i = 0; i < count && found < cap; i += 1) {
        const Tile *tile = tiles[i];
        if (tile->r < bounds[0] || tile->r > bounds[3] ||
            tile->g < bounds[1] || tile->g > bounds[4] ||
            tile->b < bounds[2] || tile->b > bounds[5]) {
            continue;
        }
        int dr = tile->r - center[0];
        int dg = tile->g - center[1];
        int db = tile->b - center[2];
        if (dr < 0) {
            dr = -dr;
        }
        if (dg < 0) {
            dg = -dg;
        }
        if (db < 0) {
            db = -db;
        }
        hits[found].dist = dr + dg + db;
        hits[found].tid = tile->tid;
        hits[found].stock = tile->stock;
        found += 1;
    }
    qsort(hits, (size_t)found, sizeof(Hit), cmp_hit);
    if (found > top) {
        found = top;
    }
    return found;
}
