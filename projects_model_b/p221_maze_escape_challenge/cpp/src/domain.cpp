#include "common.hpp"

using namespace std;
using namespace engine;

static bool on_corridor(const Run &run, int row, int col) {
    return row == 0 || (col == run.width - 2 && row >= 1) ||
           (row == run.height - 1 && col >= run.width - 2);
}

static TileState raw_tile(const Run &run, int row, int col) {
    if (on_corridor(run, row, col)) {
        if ((row * 31 + col * 17 + run.level * 19) % 23 == 0) {
            return TileState::Trap;
        }
        return TileState::Floor;
    }
    if (row == 0 || col == 0 || row == run.height - 1 || col == run.width - 1) {
        return TileState::Wall;
    }
    return (row * 11 + col * 7 + run.level * 5) % 9 >= 6 ? TileState::Floor : TileState::Wall;
}

int engine::level_height(int level) {
    return 7 + (level - 1) % 3;
}

int engine::level_width(int level) {
    return 8 + (level - 1) % 4;
}

Run engine::create_run(int run_id, int level, int budget) {
    Run run;
    run.run_id = run_id;
    run.level = level;
    run.height = level_height(level);
    run.width = level_width(level);
    run.budget = budget;
    run.energy = budget;
    run.status = "ACTIVE";
    return run;
}

bool engine::in_bounds(const Run &run, int row, int col) {
    return row >= 0 && row < run.height && col >= 0 && col < run.width;
}

string engine::tile_type(const Run &run, int row, int col) {
    if (!in_bounds(run, row, col)) {
        return "NONE";
    }
    if (row == 0 && col == 0) {
        return "START";
    }
    if (row == run.height - 1 && col == run.width - 1) {
        return "EXIT";
    }
    TileState tile = raw_tile(run, row, col);
    if (tile == TileState::Wall) {
        return "WALL";
    }
    if (tile == TileState::Trap) {
        return "TRAP";
    }
    return "FLOOR";
}

Saved engine::snapshot(const Run &run) {
    Saved saved;
    saved.pos_r = run.pos_r;
    saved.pos_c = run.pos_c;
    saved.energy = run.energy;
    saved.steps = run.steps;
    saved.traps = run.traps;
    saved.status = run.status;
    return saved;
}

void engine::restore(Run &run, const Saved &saved) {
    run.pos_r = saved.pos_r;
    run.pos_c = saved.pos_c;
    run.energy = saved.energy;
    run.steps = saved.steps;
    run.traps = saved.traps;
    run.status = saved.status;
}
