#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(Registry));
    dom_init(&registry->board);
}

bool reg_has_game(const Registry *registry) {
    return registry->has_board;
}

void reg_start(Registry *registry, const Board *source, int64_t moves, int64_t target) {
    ++registry->games;
    registry->board = *source;
    registry->has_board = true;
    registry->moves_left = moves;
    registry->move_limit = moves;
    registry->target = target;
    registry->score = 0;
    registry->cleared = 0;
    registry->max_chain = 0;
    registry->active = true;
}

bool reg_update_active(Registry *registry) {
    registry->active = reg_has_game(registry) && registry->moves_left > 0 &&
                       registry->cleared < registry->target;
    return registry->active;
}

void reg_complete_swap(Registry *registry, int64_t moves_used) {
    registry->moves_left -= moves_used;
    if (registry->moves_left < 0) {
        registry->moves_left = 0;
    }
    reg_update_active(registry);
}

Snapshot reg_snapshot(const Registry *registry) {
    Snapshot saved;
    saved.board = registry->board;
    saved.moves_left = registry->moves_left;
    saved.score = registry->score;
    saved.cleared = registry->cleared;
    saved.max_chain = registry->max_chain;
    saved.active = registry->active;
    return saved;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->board = snapshot->board;
    registry->moves_left = snapshot->moves_left;
    registry->score = snapshot->score;
    registry->cleared = snapshot->cleared;
    registry->max_chain = snapshot->max_chain;
    reg_update_active(registry);
}

int64_t reg_cell_count(const Registry *registry, int color) {
    int64_t total = 0;
    int index;
    if (!reg_has_game(registry)) {
        return 0;
    }
    for (index = 0; index < registry->board.width * registry->board.height; ++index) {
        if (registry->board.cells[index] == color) {
            ++total;
        }
    }
    return total;
}

int64_t reg_filled_count(const Registry *registry) {
    int64_t total = 0;
    int index;
    if (!reg_has_game(registry)) {
        return 0;
    }
    for (index = 0; index < registry->board.width * registry->board.height; ++index) {
        if (registry->board.cells[index] != 0) {
            ++total;
        }
    }
    return total;
}
