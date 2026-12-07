#include "common.h"

static void ops_init_state(Engine *engine, const char *difficulty) {
    Cell cells[SUDOKU_CELLS];
    snprintf(engine->difficulty, sizeof(engine->difficulty), "%s", difficulty);
    dom_build_cells(difficulty, cells);
    reg_load_cells(&engine->registry, cells);
    jrn_clear(&engine->journal);
    engine->moves = 0;
    engine->hints_count = 0;
    engine->undos = 0;
}

void ops_engine_init(Engine *engine) {
    ops_init_state(engine, "EASY");
}

StatusCode ops_init(Engine *engine, const Request *request, char *out, size_t cap) {
    const char *difficulty = request->has_difficulty ? request->difficulty : "EASY";
    int filled;
    ops_init_state(engine, difficulty);
    filled = reg_filled(&engine->registry);
    snprintf(out, cap, "OK INIT difficulty=%s givens=%d filled=%d",
             difficulty_text(engine->difficulty), filled, filled);
    return ST_OK;
}

StatusCode ops_place(Engine *engine, const Request *request, char *out, size_t cap) {
    int row = request->r;
    int col = request->c;
    int value = request->v;
    if (!dom_in_bounds(row, col)) return ST_SCOPE;
    if (!dom_valid_symbol(value)) return ST_BAD_ARG;
    if (reg_is_given(&engine->registry, row, col)) return ST_FIXED;
    if (reg_occupied(&engine->registry, row, col)) return ST_OCCUPIED;
    if (reg_would_conflict(&engine->registry, row, col, value)) return ST_CONFLICT;
    jrn_record(&engine->journal, &engine->registry, engine->moves, engine->hints_count, engine->undos);
    reg_assign(&engine->registry, row, col, value);
    ++engine->moves;
    snprintf(out, cap, "OK PLACE r=%d c=%d v=%d filled=%d errors=%d", row, col, value,
             reg_filled(&engine->registry), reg_conflict_units(&engine->registry));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Request *request, char *out, size_t cap) {
    int row = request->r;
    int col = request->c;
    if (!dom_in_bounds(row, col)) return ST_SCOPE;
    if (reg_is_given(&engine->registry, row, col)) return ST_FIXED;
    if (!reg_occupied(&engine->registry, row, col)) return ST_EMPTY_CELL;
    jrn_record(&engine->journal, &engine->registry, engine->moves, engine->hints_count, engine->undos);
    reg_clear_cell(&engine->registry, row, col);
    ++engine->moves;
    snprintf(out, cap, "OK REMOVE r=%d c=%d filled=%d errors=%d", row, col,
             reg_filled(&engine->registry), reg_conflict_units(&engine->registry));
    return ST_OK;
}

StatusCode ops_hint(Engine *engine, const Request *request, char *out, size_t cap) {
    Hint hint;
    (void)request;
    if (!srch_best_hint(&engine->registry, &hint)) return ST_NO_HINT;
    jrn_record(&engine->journal, &engine->registry, engine->moves, engine->hints_count, engine->undos);
    ++engine->hints_count;
    snprintf(out, cap, "OK HINT r=%d c=%d v=%d candidates=%d", hint.row, hint.col,
             hint.value, hint.candidates);
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, const Request *request, char *out, size_t cap) {
    int amount = request->n;
    int restored = 0;
    if (amount < 1) return ST_BAD_ARG;
    while (restored < amount) {
        Snapshot snapshot;
        if (!jrn_pop(&engine->journal, &snapshot)) break;
        reg_restore_grid(&engine->registry, snapshot.grid);
        engine->moves = snapshot.moves;
        engine->hints_count = snapshot.hints;
        engine->undos = snapshot.undos;
        ++engine->undos;
        ++restored;
    }
    if (restored == 0) return ST_EMPTY;
    snprintf(out, cap, "OK UNDO n=%d history=%d moves=%d", restored,
             jrn_size(&engine->journal), engine->moves);
    return ST_OK;
}

StatusCode ops_check(Engine *engine, const Request *request, char *out, size_t cap) {
    int filled = reg_filled(&engine->registry);
    int errors = reg_conflict_units(&engine->registry);
    int candidates = srch_total_candidates(&engine->registry);
    int solved = filled == 81 && errors == 0;
    const char *status = errors > 0 ? "conflict" : (filled == 81 ? "solved" : "progress");
    int score;
    (void)request;
    score = met_score(filled, engine->difficulty, engine->moves, engine->hints_count, engine->undos, solved);
    met_format_check(out, cap, status, filled, errors, candidates, score);
    return ST_OK;
}

StatusCode ops_stats(Engine *engine, const Request *request, char *out, size_t cap) {
    int filled = reg_filled(&engine->registry);
    int errors = reg_conflict_units(&engine->registry);
    int candidates = srch_total_candidates(&engine->registry);
    int solved = filled == 81 && errors == 0;
    int score;
    (void)request;
    score = met_score(filled, engine->difficulty, engine->moves, engine->hints_count, engine->undos, solved);
    met_format_stats(out, cap, engine->difficulty, filled, errors, candidates,
                     engine->moves, engine->hints_count, engine->undos, score, solved);
    return ST_OK;
}
