#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_clear(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

bool reg_add(Registry *registry, const Block *block) {
    if (registry->count >= registry->capacity) {
        int next = registry->capacity == 0 ? 16 : registry->capacity * 2;
        Block *grown = (Block *)realloc(registry->items, (size_t)next * sizeof(Block));
        if (grown == NULL) return false;
        registry->items = grown;
        registry->capacity = next;
    }
    registry->items[registry->count++] = *block;
    return true;
}

Block *reg_find(Registry *registry, int id) {
    int i;
    for (i = 0; i < registry->count; i++) {
        if (registry->items[i].id == id) return &registry->items[i];
    }
    return NULL;
}

int reg_coverage(const Registry *registry) {
    int total = 0;
    int i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].status, "placed") == 0) total += registry->items[i].area;
    }
    return total;
}

int reg_placed_count(const Registry *registry) {
    int total = 0;
    int i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].status, "placed") == 0) total++;
    }
    return total;
}

int reg_removed_count(const Registry *registry) {
    int total = 0;
    int i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].status, "removed") == 0) total++;
    }
    return total;
}

bool reg_occupied(const Registry *registry, int row, int col, int ignore_id) {
    int i;
    for (i = 0; i < registry->count; i++) {
        const Block *block = &registry->items[i];
        Shape shape;
        int c;
        if (strcmp(block->status, "placed") != 0 || block->id == ignore_id) continue;
        dom_footprint(block->kind, block->rot, block->row, block->col, &shape);
        for (c = 0; c < shape.count; c++) {
            if (shape.items[c].row == row && shape.items[c].col == col) return true;
        }
    }
    return false;
}

bool reg_restore(Registry *registry, const Block *blocks, int count) {
    int i;
    reg_clear(registry);
    for (i = 0; i < count; i++) {
        if (!reg_add(registry, &blocks[i])) return false;
    }
    return true;
}
