/* Deterministic multi-key ranking and top-K selection. */

#include "app.h"

long long rank_score(const Tile *tile) {
    long long area = (long long)tile->w * tile->h;
    return (area * (tile->tone + 1)) / 256;
}

static int rank_cmp(const void *left, const void *right) {
    const Tile *a = (const Tile *)left;
    const Tile *b = (const Tile *)right;
    long long area_a = (long long)a->w * a->h;
    long long area_b = (long long)b->w * b->h;
    if (area_a != area_b) {
        return area_a > area_b ? -1 : 1;
    }
    if (a->tone != b->tone) {
        return a->tone > b->tone ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

int rank_all(const Store *st, Tile *out, int max) {
    int n = store_all(st, out, max);
    if (n > 1) {
        qsort(out, (size_t)n, sizeof(Tile), rank_cmp);
    }
    return n;
}

int rank_top(const Store *st, long long k, Tile *out, int max) {
    Tile ordered[TILE_MAX];
    int n = rank_all(st, ordered, TILE_MAX);
    long long limit = k;
    int i = 0;
    if (k <= 0) {
        return 0;
    }
    if (limit > (long long)n) {
        limit = (long long)n;
    }
    while (i < limit && i < max) {
        out[i] = ordered[i];
        i += 1;
    }
    return i;
}

void rank_render(const Store *st, long long k) {
    Tile chosen[TILE_MAX];
    int n = rank_top(st, k, chosen, TILE_MAX);
    int i = 0;
    printf("RANK %d\n", n);
    while (i < n) {
        long long area = (long long)chosen[i].w * chosen[i].h;
        printf("%d %s %lld %lld\n", i + 1, chosen[i].tid, area,
               rank_score(&chosen[i]));
        i += 1;
    }
}

int rank_best_tone(const Store *st, Tile *out) {
    Tile tiles[TILE_MAX];
    int n = store_all(st, tiles, TILE_MAX);
    int best = -1;
    int i = 0;
    while (i < n) {
        if (best < 0) {
            best = i;
        } else if (tiles[i].tone > tiles[best].tone) {
            best = i;
        } else if (tiles[i].tone == tiles[best].tone &&
                   strcmp(tiles[i].tid, tiles[best].tid) < 0) {
            best = i;
        }
        i += 1;
    }
    if (best < 0) {
        return 0;
    }
    *out = tiles[best];
    return 1;
}
