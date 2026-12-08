#include "common.h"

char *reg_slot(const Mosaic *mosaic, int cell) {
    return mosaic->cells + (size_t)cell * SLOT;
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
}

void reg_destroy(Registry *reg) {
    for (int i = 0; i < reg->mosaic_count; i += 1) {
        free(reg->mosaics[i].cells);
        reg->mosaics[i].cells = NULL;
    }
    reg->mosaic_count = 0;
    reg->tile_count = 0;
}

Tile *reg_tile(Registry *reg, const char *tid) {
    for (int i = 0; i < reg->tile_count; i += 1) {
        if (strcmp(reg->tiles[i].tid, tid) == 0) {
            return &reg->tiles[i];
        }
    }
    return NULL;
}

const Tile *reg_tile_const(const Registry *reg, const char *tid) {
    for (int i = 0; i < reg->tile_count; i += 1) {
        if (strcmp(reg->tiles[i].tid, tid) == 0) {
            return &reg->tiles[i];
        }
    }
    return NULL;
}

Mosaic *reg_mosaic(Registry *reg, const char *mid) {
    for (int i = 0; i < reg->mosaic_count; i += 1) {
        if (strcmp(reg->mosaics[i].mid, mid) == 0) {
            return &reg->mosaics[i];
        }
    }
    return NULL;
}

Tile *reg_put_tile(Registry *reg, const char *tid, int r, int g, int b,
                   int64_t stock) {
    Tile *existing = reg_tile(reg, tid);
    if (existing != NULL) {
        existing->r = r;
        existing->g = g;
        existing->b = b;
        existing->stock = stock;
        return existing;
    }
    if (reg->tile_count >= MAX_TILES) {
        return NULL;
    }
    Tile *fresh = &reg->tiles[reg->tile_count];
    memset(fresh, 0, sizeof(Tile));
    snprintf(fresh->tid, sizeof(fresh->tid), "%s", tid);
    fresh->r = r;
    fresh->g = g;
    fresh->b = b;
    fresh->stock = stock;
    reg->tile_count += 1;
    return fresh;
}

Mosaic *reg_add_mosaic(Registry *reg, const char *mid, int cols, int rows,
                       int mode) {
    if (reg->mosaic_count >= MAX_MOSAICS) {
        return NULL;
    }
    Mosaic *mosaic = &reg->mosaics[reg->mosaic_count];
    memset(mosaic, 0, sizeof(Mosaic));
    snprintf(mosaic->mid, sizeof(mosaic->mid), "%s", mid);
    mosaic->cols = cols;
    mosaic->rows = rows;
    mosaic->mode = mode;
    mosaic->cells = (char *)calloc((size_t)(cols * rows), SLOT);
    if (mosaic->cells == NULL) {
        return NULL;
    }
    reg->mosaic_count += 1;
    return mosaic;
}

int reg_filled(const Mosaic *mosaic) {
    int filled = 0;
    int total = mosaic->cols * mosaic->rows;
    for (int i = 0; i < total; i += 1) {
        if (reg_slot(mosaic, i)[0] != '\0') {
            filled += 1;
        }
    }
    return filled;
}

static int cmp_tile_ptr(const void *pa, const void *pb) {
    const Tile *left = *(const Tile *const *)pa;
    const Tile *right = *(const Tile *const *)pb;
    return strcmp(left->tid, right->tid);
}

int reg_tile_ids(const Registry *reg, const Tile **out, int cap) {
    int count = 0;
    for (int i = 0; i < reg->tile_count && count < cap; i += 1) {
        out[count] = &reg->tiles[i];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(const Tile *), cmp_tile_ptr);
    return count;
}

int64_t reg_total_tiles(const Registry *reg) {
    return (int64_t)reg->tile_count;
}

int64_t reg_total_stock(const Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < reg->tile_count; i += 1) {
        total += reg->tiles[i].stock;
    }
    return total;
}
