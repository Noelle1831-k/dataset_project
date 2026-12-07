#include "common.h"

static int64_t field_value(const Board *board, UpdateField field) {
    switch (field) {
        case UF_PLACED: return board->placed;
        case UF_MOVES: return board->moves;
        case UF_ELAPSED: return board->elapsed;
        default: return board->hints;
    }
}

static void field_assign(Board *board, UpdateField field, int64_t value) {
    switch (field) {
        case UF_PLACED: board->placed = value; break;
        case UF_MOVES: board->moves = value; break;
        case UF_ELAPSED: board->elapsed = value; break;
        default: board->hints = value; break;
    }
}

StatusCode ops_register(Registry *reg, Journal *journal, const char *id,
                        int difficulty, int64_t pieces) {
    Board board;
    StatusCode code;
    if (reg_get(reg, id) != NULL) {
        return ST_DUPLICATE;
    }
    code = dom_make(id, difficulty, pieces, &board);
    if (code != ST_OK) {
        return code;
    }
    code = jrn_capture(journal, reg);
    if (code != ST_OK) {
        return code;
    }
    return reg_add(reg, &board);
}

StatusCode ops_update(Registry *reg, Journal *journal, const char *id,
                      const UpdateSpec *spec, int *completed_now) {
    Board *board = reg_get(reg, id);
    int was_complete;
    int i;
    StatusCode code;
    *completed_now = 0;
    if (board == NULL) { return ST_NOT_FOUND; }
    for (i = 0; i < spec->count; i++) {
        int64_t value = spec->pairs[i].value;
        if (spec->pairs[i].field == UF_PLACED && value > board->pieces) { return ST_RANGE; }
        if (value < field_value(board, spec->pairs[i].field)) { return ST_RANGE; }
    }
    was_complete = dom_is_complete(board);
    code = jrn_capture(journal, reg);
    if (code != ST_OK) {
        return code;
    }
    for (i = 0; i < spec->count; i++) {
        field_assign(board, spec->pairs[i].field, spec->pairs[i].value);
    }
    if (!was_complete && dom_is_complete(board)) { *completed_now = 1; }
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const char *id) {
    StatusCode code;
    if (reg_get(reg, id) == NULL) { return ST_NOT_FOUND; }
    code = jrn_capture(journal, reg);
    if (code != ST_OK) {
        return code;
    }
    return reg_remove(reg, id);
}

StatusCode ops_rollback(Registry *reg, Journal *journal, int64_t steps) {
    return jrn_rollback(journal, reg, steps);
}
