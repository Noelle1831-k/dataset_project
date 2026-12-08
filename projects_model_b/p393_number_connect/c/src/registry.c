#include "common.h"

void reg_init(Registry *reg, int64_t cap) {
    reg->cap = cap;
    reg->tile_count = 0;
    reg->path_count = 0;
    reg->links = 0;
}

void reg_reset(Registry *reg, int64_t cap) {
    int64_t index;
    for (index = 0; index < reg->path_count; index++) {
        dom_path_release(&reg->paths[index]);
    }
    reg->cap = cap;
    reg->tile_count = 0;
    reg->path_count = 0;
    reg->links = 0;
}

void reg_release(Registry *reg) {
    reg_reset(reg, 0);
}

Tile *reg_find(Registry *reg, int64_t tid) {
    int64_t index;
    for (index = 0; index < reg->tile_count; index++) {
        if (reg->tiles[index].tid == tid) {
            return &reg->tiles[index];
        }
    }
    return NULL;
}

bool reg_is_full(const Registry *reg) {
    return reg->tile_count >= reg->cap;
}

bool reg_insert(Registry *reg, const Tile *tile) {
    if (reg->tile_count >= NC_MAX_TILES) {
        return false;
    }
    reg->tiles[reg->tile_count] = *tile;
    reg->tile_count++;
    return true;
}

Path *reg_path_of(Registry *reg, const Tile *tile) {
    if (tile->path == 0) {
        return NULL;
    }
    return &reg->paths[tile->path - 1];
}

void reg_snapshot(Registry *reg, Snapshot *out) {
    int64_t index;
    out->cap = reg->cap;
    out->links = reg->links;
    out->tile_count = reg->tile_count;
    out->path_count = reg->path_count;
    out->tiles = (TileRow *)malloc(sizeof(TileRow) * (size_t)(reg->tile_count > 0 ? reg->tile_count : 1));
    for (index = 0; index < reg->tile_count; index++) {
        Tile *tile = &reg->tiles[index];
        out->tiles[index].tid = tile->tid;
        out->tiles[index].num = tile->num;
        out->tiles[index].x = tile->x;
        out->tiles[index].y = tile->y;
        out->tiles[index].path = tile->path;
    }
    out->paths = (PathRow *)malloc(sizeof(PathRow) * (size_t)(reg->path_count > 0 ? reg->path_count : 1));
    for (index = 0; index < reg->path_count; index++) {
        Path *path = &reg->paths[index];
        PathRow *row = &out->paths[index];
        int64_t step;
        row->head = path->head;
        row->gap = path->gap;
        row->score = path->score;
        row->count = path->count;
        row->ids = (int64_t *)malloc(sizeof(int64_t) * (size_t)(path->count > 0 ? path->count : 1));
        for (step = 0; step < path->count; step++) {
            row->ids[step] = path->tiles[step].tid;
        }
    }
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    int64_t index;
    for (index = 0; index < reg->path_count; index++) {
        dom_path_release(&reg->paths[index]);
    }
    reg->cap = snap->cap;
    reg->links = snap->links;
    reg->tile_count = snap->tile_count;
    for (index = 0; index < snap->tile_count; index++) {
        TileRow *row = &snap->tiles[index];
        Tile *tile = &reg->tiles[index];
        tile->tid = row->tid;
        tile->num = row->num;
        tile->x = row->x;
        tile->y = row->y;
        tile->path = row->path;
    }
    reg->path_count = snap->path_count;
    for (index = 0; index < snap->path_count; index++) {
        PathRow *row = &snap->paths[index];
        Path *path = &reg->paths[index];
        int64_t step;
        path->head = row->head;
        path->gap = row->gap;
        path->score = row->score;
        path->count = row->count;
        path->cap = row->count > 0 ? row->count : 1;
        path->tiles = (Tile *)malloc(sizeof(Tile) * (size_t)path->cap);
        for (step = 0; step < row->count; step++) {
            Tile *source = reg_find(reg, row->ids[step]);
            if (source != NULL) {
                path->tiles[step] = *source;
            }
        }
    }
}
