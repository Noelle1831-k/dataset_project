#include "common.h"

static bool dom_on_corridor(const Run *run, int row, int col) {
    return row == 0 || (col == run->width - 2 && row >= 1) ||
           (row == run->height - 1 && col >= run->width - 2);
}

static TileCode dom_raw_tile(const Run *run, int row, int col) {
    if (dom_on_corridor(run, row, col)) {
        if ((row * 31 + col * 17 + run->level * 19) % 23 == 0) {
            return TILE_TRAP;
        }
        return TILE_FLOOR;
    }
    if (row == 0 || col == 0 || row == run->height - 1 || col == run->width - 1) {
        return TILE_WALL;
    }
    return (row * 11 + col * 7 + run->level * 5) % 9 >= 6 ? TILE_FLOOR : TILE_WALL;
}

int dom_level_height(int level) {
    return 7 + (level - 1) % 3;
}

int dom_level_width(int level) {
    return 8 + (level - 1) % 4;
}

void dom_create_run(Run *run, int run_id, int level, int budget) {
    memset(run, 0, sizeof(*run));
    run->run_id = run_id;
    run->level = level;
    run->height = dom_level_height(level);
    run->width = dom_level_width(level);
    run->budget = budget;
    run->energy = budget;
    snprintf(run->status, sizeof(run->status), "ACTIVE");
}

bool dom_in_bounds(const Run *run, int row, int col) {
    return row >= 0 && row < run->height && col >= 0 && col < run->width;
}

const char *dom_tile_type(const Run *run, int row, int col) {
    if (!dom_in_bounds(run, row, col)) {
        return "NONE";
    }
    if (row == 0 && col == 0) {
        return "START";
    }
    if (row == run->height - 1 && col == run->width - 1) {
        return "EXIT";
    }
    switch (dom_raw_tile(run, row, col)) {
    case TILE_WALL: return "WALL";
    case TILE_TRAP: return "TRAP";
    default: return "FLOOR";
    }
}

void dom_snapshot(const Run *run, Saved *saved) {
    saved->pos_r = run->pos_r;
    saved->pos_c = run->pos_c;
    saved->energy = run->energy;
    saved->steps = run->steps;
    saved->traps = run->traps;
    snprintf(saved->status, sizeof(saved->status), "%s", run->status);
}

void dom_restore(Run *run, const Saved *saved) {
    run->pos_r = saved->pos_r;
    run->pos_c = saved->pos_c;
    run->energy = saved->energy;
    run->steps = saved->steps;
    run->traps = saved->traps;
    snprintf(run->status, sizeof(run->status), "%s", saved->status);
}
