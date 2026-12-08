#include "common.h"

int64_t dom_score(int64_t length, int64_t gap) {
    int64_t steps = length - 1;
    int64_t raw;
    if (steps <= 0) {
        return 0;
    }
    raw = 1000 * steps + 40 * steps * steps - gap;
    return raw < 0 ? 0 : raw;
}

bool dom_chain_ok(int64_t prev_num, int64_t next_num) {
    return next_num == prev_num + 1;
}

void dom_path_init(Path *path, int64_t head, const Tile *first) {
    memset(path, 0, sizeof(Path));
    path->head = head;
    path->cap = 4;
    path->count = 1;
    path->tiles = (Tile *)malloc(sizeof(Tile) * (size_t)path->cap);
    if (path->tiles != NULL) {
        path->tiles[0] = *first;
    }
}

bool dom_path_push(Path *path, const Tile *tile) {
    Tile *grown;
    const Tile *prev;
    if (path->tiles == NULL) {
        return false;
    }
    prev = &path->tiles[path->count - 1];
    path->gap += llabs(tile->x - prev->x) + llabs(tile->y - prev->y);
    if (path->count == path->cap) {
        int64_t next_cap = path->cap * 2;
        grown = (Tile *)realloc(path->tiles, sizeof(Tile) * (size_t)next_cap);
        if (grown == NULL) {
            return false;
        }
        path->tiles = grown;
        path->cap = next_cap;
    }
    path->tiles[path->count] = *tile;
    path->count++;
    path->score = dom_score(path->count, path->gap);
    return true;
}

void dom_path_release(Path *path) {
    free(path->tiles);
    path->tiles = NULL;
    path->count = 0;
    path->cap = 0;
}

int dom_compare(const Path *left, const Path *right) {
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->head != right->head) {
        return left->head < right->head ? -1 : 1;
    }
    if (left->count != right->count) {
        return left->count > right->count ? -1 : 1;
    }
    return 0;
}
