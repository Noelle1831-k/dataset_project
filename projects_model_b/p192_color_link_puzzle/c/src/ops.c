#include "common.h"

StatusCode ops_start(Game *game, int rows, int cols, int level, int colors, Board **out) {
    game->active = true;
    game->board = dom_board(rows, cols, level, colors);
    reg_reset(&game->registry);
    jrn_clear(&game->journal);
    *out = &game->board;
    return ST_OK;
}

StatusCode ops_require(Game *game, Board **out) {
    if (!game->active) return ST_STATE;
    *out = &game->board;
    return ST_OK;
}

StatusCode ops_link(Game *game, int r1, int c1, int r2, int c2, LinkEvent *out) {
    Board *board = NULL;
    StatusCode status = ops_require(game, &board);
    if (status != ST_OK) return status;
    if (board->moves <= 0) return ST_LIMIT;
    if (!dom_in_bounds(board, r1, c1) || !dom_in_bounds(board, r2, c2)) return ST_BOUNDS;
    int color = dom_color_at(board, r1, c1);
    if (color == 0 || color != dom_color_at(board, r2, c2)) return ST_COLOR;
    if (abs(r1 - r2) + abs(c1 - c2) != 1) return ST_ADJ;

    Board snapshot = dom_clone(board);
    int64_t old_score = board->score;
    int new_combo = board->prev_color == color ? (int)board->combo + 1 : 1;
    int size = dom_clear_component(board, r1, c1);
    int64_t base = 30 + board->level * 8 + size * 10 + (board->colors - color) * 3;
    int64_t gain = base * new_combo;
    Link link;
    status = reg_add(&game->registry, color, size, gain, new_combo, &link);
    if (status != ST_OK) return status;
    jrn_record(&game->journal, &snapshot, link.id);

    board->score += gain;
    board->moves -= 1;
    board->combo = new_combo;
    board->prev_color = color;
    board->cleared += size;
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", link.id);
    out->color = color;
    out->size = size;
    out->combo = new_combo;
    out->gain = gain;
    out->score = board->score;
    out->moves = board->moves;
    out->crossed = old_score < board->target && board->score >= board->target;
    out->target = board->target;
    return ST_OK;
}

StatusCode ops_undo(Game *game, int count, UndoEvent *out) {
    Board *board = NULL;
    StatusCode status = ops_require(game, &board);
    if (status != ST_OK) return status;
    if (count > jrn_depth(&game->journal)) return ST_EMPTY;
    for (int i = 0; i < count; ++i) {
        Board restored;
        status = jrn_replay(&game->journal, &game->registry, &restored);
        if (status != ST_OK) return status;
        game->board = restored;
    }
    out->count = count;
    out->depth = jrn_depth(&game->journal);
    out->score = game->board.score;
    out->moves = game->board.moves;
    return ST_OK;
}
