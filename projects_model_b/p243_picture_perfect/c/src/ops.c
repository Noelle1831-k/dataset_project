#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "row", "col", "edges"};
static const char *PLACE_KEYS[] = {"id", "rot"};
static const char *ROTATE_KEYS[] = {"id", "steps"};
static const char *REMOVE_KEYS[] = {"id"};
static const char *ROLLBACK_KEYS[] = {"k"};

static StatusCode fail(StatusCode status, OpsResult *result) {
    memset(result, 0, sizeof(*result));
    result->status = status;
    return status;
}

static StatusCode status_result(const Piece *piece, const char *kind, OpsResult *result) {
    memset(result, 0, sizeof(*result));
    result->status = ST_OK;
    snprintf(result->kind, sizeof(result->kind), "%s", kind);
    result->id = piece->id;
    result->rot = piece->rot;
    result->fit = piece->fit;
    result->grade = dom_grade(piece->fit);
    return ST_OK;
}

StatusCode ops_register(Registry *reg, const Command *cmd, OpsResult *result) {
    if (lex_stray_key(cmd, REGISTER_KEYS, 4)) {
        return fail(ST_BAD_ARG, result);
    }
    int64_t id = 0;
    int64_t row = 0;
    int64_t col = 0;
    int64_t edges[4] = {0, 0, 0, 0};
    StatusCode status = lex_arg_int(cmd, "id", 1, 9999, &id);
    if (status == ST_OK) {
        status = lex_arg_int(cmd, "row", 0, 49, &row);
    }
    if (status == ST_OK) {
        status = lex_arg_int(cmd, "col", 0, 49, &col);
    }
    if (status == ST_OK) {
        status = lex_arg_edges(cmd, "edges", edges);
    }
    if (status != ST_OK) {
        return fail(status, result);
    }
    Piece piece;
    dom_build_piece(&piece, id, row, col, edges);
    status = reg_add(reg, &piece);
    if (status != ST_OK) {
        return fail(status, result);
    }
    memset(result, 0, sizeof(*result));
    result->status = ST_OK;
    snprintf(result->kind, sizeof(result->kind), "REGISTER");
    result->id = id;
    result->row = row;
    result->col = col;
    return ST_OK;
}

StatusCode ops_place(Registry *reg, Journal *journal, const Command *cmd, OpsResult *result) {
    if (lex_stray_key(cmd, PLACE_KEYS, 2)) {
        return fail(ST_BAD_ARG, result);
    }
    int64_t id = 0;
    int64_t rot = 0;
    StatusCode status = lex_arg_int(cmd, "id", 1, 9999, &id);
    if (status == ST_OK) {
        status = lex_arg_int_default(cmd, "rot", 0, 3, 0, &rot);
    }
    if (status != ST_OK) {
        return fail(status, result);
    }
    Piece *piece = reg_get(reg, id);
    if (piece == NULL) {
        return fail(ST_UNKNOWN_ID, result);
    }
    if (piece->placed) {
        return fail(ST_ALREADY_PLACED, result);
    }
    jrn_record(journal, piece);
    piece->rot = rot;
    reg_mark(reg, piece, true);
    piece->fit = dom_evaluate_fit(piece, reg);
    return status_result(piece, "PLACE", result);
}

StatusCode ops_rotate(Registry *reg, Journal *journal, const Command *cmd, OpsResult *result) {
    if (lex_stray_key(cmd, ROTATE_KEYS, 2)) {
        return fail(ST_BAD_ARG, result);
    }
    int64_t id = 0;
    int64_t steps = 0;
    StatusCode status = lex_arg_int(cmd, "id", 1, 9999, &id);
    if (status == ST_OK) {
        status = lex_arg_int(cmd, "steps", 1, 3, &steps);
    }
    if (status != ST_OK) {
        return fail(status, result);
    }
    Piece *piece = reg_get(reg, id);
    if (piece == NULL) {
        return fail(ST_UNKNOWN_ID, result);
    }
    if (!piece->placed) {
        return fail(ST_NOT_PLACED, result);
    }
    jrn_record(journal, piece);
    piece->rot = (piece->rot + steps) % 4;
    piece->fit = dom_evaluate_fit(piece, reg);
    return status_result(piece, "ROTATE", result);
}

StatusCode ops_remove(Registry *reg, Journal *journal, const Command *cmd, OpsResult *result) {
    if (lex_stray_key(cmd, REMOVE_KEYS, 1)) {
        return fail(ST_BAD_ARG, result);
    }
    int64_t id = 0;
    StatusCode status = lex_arg_int(cmd, "id", 1, 9999, &id);
    if (status != ST_OK) {
        return fail(status, result);
    }
    Piece *piece = reg_get(reg, id);
    if (piece == NULL) {
        return fail(ST_UNKNOWN_ID, result);
    }
    if (!piece->placed) {
        return fail(ST_NOT_PLACED, result);
    }
    jrn_record(journal, piece);
    reg_mark(reg, piece, false);
    piece->fit = 0;
    memset(result, 0, sizeof(*result));
    result->status = ST_OK;
    snprintf(result->kind, sizeof(result->kind), "REMOVE");
    result->id = id;
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const Command *cmd, OpsResult *result) {
    if (lex_stray_key(cmd, ROLLBACK_KEYS, 1)) {
        return fail(ST_BAD_ARG, result);
    }
    int64_t count = 0;
    StatusCode status = lex_arg_int(cmd, "k", 1, 256, &count);
    if (status != ST_OK) {
        return fail(status, result);
    }
    if (jrn_size(journal) == 0) {
        return fail(ST_NO_HISTORY, result);
    }
    const int applied = jrn_undo(journal, reg, count);
    memset(result, 0, sizeof(*result));
    result->status = ST_OK;
    snprintf(result->kind, sizeof(result->kind), "ROLLBACK");
    result->applied = applied;
    result->remaining = jrn_size(journal);
    return ST_OK;
}
