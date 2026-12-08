#include "common.h"

static StatusCode require_board(const Game *game) {
    if (!game->state.initialized) return ST_NO_PUZZLE;
    return ST_OK;
}

StatusCode ops_init(Game *game, const Puzzle *puzzle) {
    game->state.puzzle = *puzzle;
    reg_clear(&game->state.registry);
    game->state.initialized = 1;
    jrn_reset(&game->journal);
    return ST_OK;
}

StatusCode ops_place(Game *game, const char *ident, int shape, int x, int y, int rot, Piece *out) {
    Piece piece;
    StatusCode status = require_board(game);
    if (status != ST_OK) return status;
    status = dom_build_piece(ident, shape, x, y, rot, &game->state.puzzle, &piece);
    if (status != ST_OK) return status;
    if (reg_count(&game->state.registry) >= dom_capacity(&game->state.puzzle)) {
        return ST_CAPACITY;
    }
    if (reg_index(&game->state.registry, ident) >= 0) return ST_DUP;
    if (reg_owner_at(&game->state.registry, x, y, NULL) >= 0) return ST_COLLISION;
    jrn_capture(&game->journal, &game->state);
    status = reg_add(&game->state.registry, &piece);
    if (status == ST_OK && out != NULL) *out = piece;
    return status;
}

StatusCode ops_shift(Game *game, const char *ident, int x, int y, int rot, Piece *out) {
    Piece piece;
    int index;
    StatusCode status = require_board(game);
    if (status != ST_OK) return status;
    index = reg_index(&game->state.registry, ident);
    if (index < 0) return ST_NOT_FOUND;
    status = dom_build_piece(ident, game->state.registry.items[index].shape,
                             x, y, rot, &game->state.puzzle, &piece);
    if (status != ST_OK) return status;
    if (reg_owner_at(&game->state.registry, x, y, ident) >= 0) return ST_COLLISION;
    jrn_capture(&game->journal, &game->state);
    status = reg_replace(&game->state.registry, &piece);
    if (status == ST_OK && out != NULL) *out = piece;
    return status;
}

StatusCode ops_remove(Game *game, const char *ident, Piece *out) {
    StatusCode status = require_board(game);
    if (status != ST_OK) return status;
    if (reg_index(&game->state.registry, ident) < 0) return ST_NOT_FOUND;
    jrn_capture(&game->journal, &game->state);
    return reg_remove(&game->state.registry, ident, out);
}

StatusCode ops_undo(Game *game, int steps) {
    GameState frame;
    StatusCode status = require_board(game);
    if (status != ST_OK) return status;
    status = jrn_undo(&game->journal, steps, &frame);
    if (status != ST_OK) return status;
    game->state = frame;
    return ST_OK;
}

const char *ops_alert(const Game *game, int fit_bp) {
    if (reg_count(&game->state.registry) >= dom_capacity(&game->state.puzzle)) {
        return "CAPACITY";
    }
    if (reg_count(&game->state.registry) > 0 && fit_bp < 2500) return "LOW_FIT";
    return "NONE";
}
