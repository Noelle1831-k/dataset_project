#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const Arrow *a = (const Arrow *)left;
    const Arrow *b = (const Arrow *)right;
    return strcmp(a->ident, b->ident);
}

void reg_reset(Registry *reg, int size, int sx, int sy, int gx, int gy) {
    memset(reg, 0, sizeof(*reg));
    reg->active = true;
    reg->size = size;
    reg->start_x = sx;
    reg->start_y = sy;
    reg->goal_x = gx;
    reg->goal_y = gy;
    reg->pos_x = sx;
    reg->pos_y = sy;
    reg->status = RUN_RUNNING;
}

bool reg_in_bounds(const Registry *reg, int x, int y) {
    return dom_valid_cell(reg->size, x, y);
}

Arrow *reg_arrow_at(Registry *reg, int x, int y) {
    for (int i = 0; i < reg->arrow_count; i++) {
        if (reg->arrows[i].x == x && reg->arrows[i].y == y) {
            return &reg->arrows[i];
        }
    }
    return NULL;
}

Arrow *reg_find_arrow(Registry *reg, const char *ident) {
    for (int i = 0; i < reg->arrow_count; i++) {
        if (strcmp(reg->arrows[i].ident, ident) == 0) {
            return &reg->arrows[i];
        }
    }
    return NULL;
}

int reg_add_arrow(Registry *reg, const char *ident, int x, int y, int dir) {
    if (reg->arrow_count >= MAX_ARROWS) {
        return 0;
    }
    Arrow *slot = &reg->arrows[reg->arrow_count];
    memcpy(slot->ident, ident, strlen(ident) + 1);
    slot->x = x;
    slot->y = y;
    slot->dir = dir;
    reg->arrow_count++;
    return 1;
}

int reg_remove_arrow(Registry *reg, const char *ident) {
    for (int i = 0; i < reg->arrow_count; i++) {
        if (strcmp(reg->arrows[i].ident, ident) == 0) {
            for (int j = i + 1; j < reg->arrow_count; j++) {
                reg->arrows[j - 1] = reg->arrows[j];
            }
            reg->arrow_count--;
            return 1;
        }
    }
    return 0;
}

void reg_capture(const Registry *reg, Snapshot *snap) {
    snap->active = reg->active;
    snap->size = reg->size;
    snap->start_x = reg->start_x;
    snap->start_y = reg->start_y;
    snap->goal_x = reg->goal_x;
    snap->goal_y = reg->goal_y;
    snap->pos_x = reg->pos_x;
    snap->pos_y = reg->pos_y;
    snap->ticks = reg->ticks;
    snap->steps = reg->steps;
    snap->status = reg->status;
    snap->arrow_count = reg->arrow_count;
    memcpy(snap->arrows, reg->arrows, sizeof(reg->arrows));
    memcpy(snap->walls, reg->walls, sizeof(reg->walls));
    snap->wall_count = reg->wall_count;
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    reg->active = snap->active;
    reg->size = snap->size;
    reg->start_x = snap->start_x;
    reg->start_y = snap->start_y;
    reg->goal_x = snap->goal_x;
    reg->goal_y = snap->goal_y;
    reg->pos_x = snap->pos_x;
    reg->pos_y = snap->pos_y;
    reg->ticks = snap->ticks;
    reg->steps = snap->steps;
    reg->status = snap->status;
    reg->arrow_count = snap->arrow_count;
    memcpy(reg->arrows, snap->arrows, sizeof(reg->arrows));
    memcpy(reg->walls, snap->walls, sizeof(reg->walls));
    reg->wall_count = snap->wall_count;
}

void reg_sort_ids(Registry *reg, Arrow *out) {
    memcpy(out, reg->arrows, sizeof(Arrow) * (size_t)reg->arrow_count);
    qsort(out, (size_t)reg->arrow_count, sizeof(Arrow), compare_ids);
}
