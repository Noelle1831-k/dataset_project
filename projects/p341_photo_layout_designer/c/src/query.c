/* Listing, point hit-testing and range scans over the tile store. */

#include "app.h"

void query_list(const Store *st) {
    Tile tiles[TILE_MAX];
    int n = store_sorted_list(st, tiles, TILE_MAX);
    int i = 0;
    printf("LIST %d\n", store_count(st));
    while (i < n) {
        printf("TILE %s %d %d %d %d %d %d %d\n", tiles[i].tid, tiles[i].x,
               tiles[i].y, tiles[i].w, tiles[i].h, tiles[i].z,
               tiles[i].border, tiles[i].tone);
        i += 1;
    }
}

int query_contains(const Tile *tile, long long px, long long py) {
    if (px < tile->x || py < tile->y) {
        return 0;
    }
    if (px >= (long long)tile->x + tile->w) {
        return 0;
    }
    if (py >= (long long)tile->y + tile->h) {
        return 0;
    }
    return 1;
}

void query_point(const Store *st, long long px, long long py) {
    Tile tiles[TILE_MAX];
    Tile hits[TILE_MAX];
    int n = store_all(st, tiles, TILE_MAX);
    int count = 0;
    int i = 0;
    while (i < n) {
        if (query_contains(&tiles[i], px, py)) {
            int j = count - 1;
            while (j >= 0) {
                int keep = 0;
                if (hits[j].z < tiles[i].z) {
                    keep = 1;
                } else if (hits[j].z == tiles[i].z &&
                           strcmp(hits[j].tid, tiles[i].tid) > 0) {
                    keep = 1;
                }
                if (!keep) {
                    break;
                }
                hits[j + 1] = hits[j];
                j -= 1;
            }
            hits[j + 1] = tiles[i];
            count += 1;
        }
        i += 1;
    }
    printf("HIT %d", count);
    i = 0;
    while (i < count) {
        printf(" %s", hits[i].tid);
        i += 1;
    }
    printf("\n");
}

int query_rect(const Store *st, long long x0, long long y0, long long x1,
               long long y1, Tile *out, int max) {
    Tile tiles[TILE_MAX];
    int n = store_all(st, tiles, TILE_MAX);
    int count = 0;
    int i = 0;
    while (i < n) {
        Tile tile = tiles[i];
        if (tile.x >= x0 && tile.x <= x1 && tile.y >= y0 && tile.y <= y1) {
            if (count < max) {
                out[count].x = tile.x;
                out[count].y = tile.y;
                out[count].w = tile.w;
                out[count].h = tile.h;
                out[count].z = tile.z;
                out[count].border = tile.border;
                out[count].tone = tile.tone;
                strcpy(out[count].tid, tile.tid);
                count += 1;
            }
        }
        i += 1;
    }
    return count;
}

int query_prefix(const Store *st, const char *prefix, Tile *out, int max) {
    Tile tiles[TILE_MAX];
    int n = store_sorted_list(st, tiles, TILE_MAX);
    int plen = (int)strlen(prefix);
    int count = 0;
    int i = 0;
    while (i < n && count < max) {
        if (strncmp(tiles[i].tid, prefix, (size_t)plen) == 0) {
            out[count] = tiles[i];
            count += 1;
        }
        i += 1;
    }
    return count;
}
