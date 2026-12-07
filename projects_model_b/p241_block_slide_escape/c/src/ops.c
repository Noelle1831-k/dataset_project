#include "common.h"

void ops_reset(Engine *engine) {
    engine->ready = 0;
    reg_reset(&engine->registry);
    jrn_reset(&engine->journal);
}

const char *ops_init(Engine *engine, int width, int height, Pos start, Pos exit_pos) {
    if (width < MIN_SIZE || width > MAX_SIZE || height < MIN_SIZE || height > MAX_SIZE) {
        return "INIT_BOUNDS";
    }
    Board draft;
    dom_init(&draft, width, height, start, exit_pos);
    if (!dom_in_bounds(&draft, start.row, start.col) ||
        !dom_in_bounds(&draft, exit_pos.row, exit_pos.col)) {
        return "INIT_COORD";
    }
    if (start.row == exit_pos.row && start.col == exit_pos.col) {
        return "INIT_SAME";
    }
    engine->board = draft;
    reg_reset(&engine->registry);
    jrn_reset(&engine->journal);
    engine->ready = 1;
    return NULL;
}

const char *ops_place(Engine *engine, int row, int col, int *block_id) {
    if (!engine->ready) {
        return "NO_INIT";
    }
    if (strcmp(engine->board.status, "ESCAPED") == 0) {
        return "GAME_OVER";
    }
    if (!dom_in_bounds(&engine->board, row, col)) {
        return "PLACE_BOUNDS";
    }
    const char *reason = dom_validate(&engine->board, row, col);
    if (reason != NULL) {
        return reason;
    }
    if (reg_at(&engine->registry, row, col) != 0) {
        return "PLACE_OCCUPIED";
    }
    if (reg_count(&engine->registry) >= MAX_BLOCKS) {
        return "PLACE_LIMIT";
    }
    jrn_record(&engine->journal, "PLACE", 0, &engine->board, &engine->registry);
    *block_id = reg_add(&engine->registry, row, col);
    return NULL;
}

const char *ops_move(Engine *engine, const char *direction, MoveInfo *info) {
    if (!engine->ready) {
        return "NO_INIT";
    }
    if (strcmp(engine->board.status, "ESCAPED") == 0) {
        return "GAME_OVER";
    }
    Pos delta;
    if (!dom_direction(direction, &delta)) {
        return "MOVE_ARGS";
    }
    int row = engine->board.player.row;
    int col = engine->board.player.col;
    int nr = row + delta.row;
    int nc = col + delta.col;
    if (!dom_in_bounds(&engine->board, nr, nc)) {
        return "MOVE_WALL";
    }
    if (reg_at(&engine->registry, nr, nc) == 0) {
        int score = 10;
        if (nr == engine->board.exit_pos.row && nc == engine->board.exit_pos.col) {
            score += 100;
        }
        jrn_record(&engine->journal, "MOVE", score, &engine->board, &engine->registry);
        engine->board.player.row = nr;
        engine->board.player.col = nc;
        engine->board.moves += 1;
        dom_snap(&engine->board);
        info->row = nr;
        info->col = nc;
        info->shifted = 0;
        return NULL;
    }
    int chain[MAX_BLOCKS];
    int chain_count = 0;
    int cr = nr;
    int cc = nc;
    while (dom_in_bounds(&engine->board, cr, cc) &&
           reg_at(&engine->registry, cr, cc) != 0) {
        chain[chain_count] = reg_at(&engine->registry, cr, cc);
        chain_count += 1;
        cr += delta.row;
        cc += delta.col;
    }
    if (!dom_in_bounds(&engine->board, cr, cc)) {
        return "MOVE_BLOCKED";
    }
    if (cr == engine->board.exit_pos.row && cc == engine->board.exit_pos.col) {
        return "MOVE_BLOCKED";
    }
    jrn_record(&engine->journal, "MOVE", 10 + 5 * chain_count,
               &engine->board, &engine->registry);
    reg_move_chain(&engine->registry, chain, chain_count, delta.row, delta.col);
    engine->board.player.row = nr;
    engine->board.player.col = nc;
    engine->board.moves += 1;
    engine->board.pushes += 1;
    engine->board.shifts += chain_count;
    dom_snap(&engine->board);
    info->row = nr;
    info->col = nc;
    info->shifted = chain_count;
    return NULL;
}

const char *ops_undo(Engine *engine, int count, int *actual) {
    if (!engine->ready) {
        return "NO_INIT";
    }
    JournalEntry entry;
    int restored = jrn_rewind(&engine->journal, count, &entry);
    if (restored == 0) {
        return "UNDO_EMPTY";
    }
    int prior_undos = engine->board.undos;
    dom_clone(&entry.board, &engine->board);
    reg_restore(&engine->registry, &entry.reg);
    engine->board.undos = prior_undos + restored;
    *actual = restored;
    return NULL;
}
