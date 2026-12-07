#include "common.h"

static const char *INIT_KEYS[] = {"rows", "cols", "budget", "goal"};
static const char *ADD_KEYS[] = {"id", "x", "y", "value", "cost", "kind"};
static const char *PLAY_KEYS[] = {"id"};

static StatusCode require_init(const Engine *engine) {
    return engine->initialized ? ST_OK : ST_NO_INIT;
}

StatusCode ops_init(Engine *engine, const LexLine *line, FILE *out) {
    StatusCode status = lex_require_exact(
        line, INIT_KEYS, sizeof(INIT_KEYS) / sizeof(INIT_KEYS[0]));
    if (status != ST_OK) {
        return status;
    }
    int64_t rows, cols, budget, goal;
    status = lex_int_arg(line, "rows", 2, 16, &rows);
    if (status == ST_OK) {
        status = lex_int_arg(line, "cols", 2, 16, &cols);
    }
    if (status == ST_OK) {
        status = lex_int_arg(line, "budget", 1, 500, &budget);
    }
    if (status == ST_OK) {
        status = lex_int_arg(line, "goal", 0, 100000, &goal);
    }
    if (status != ST_OK) {
        return status;
    }
    reg_reset(&engine->registry, (int)rows, (int)cols);
    jrn_reset(&engine->journal);
    engine->initialized = true;
    engine->rows = (int)rows;
    engine->cols = (int)cols;
    engine->budget = budget;
    engine->remaining = budget;
    engine->goal = goal;
    engine->score = 0;
    engine->moves = 0;
    fprintf(out, "OK INIT rows=%d cols=%d budget=%lld goal=%lld\n",
            engine->rows, engine->cols, (long long)engine->budget,
            (long long)engine->goal);
    return ST_OK;
}

StatusCode ops_add(Engine *engine, const LexLine *line, FILE *out) {
    StatusCode status = require_init(engine);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_exact(
        line, ADD_KEYS, sizeof(ADD_KEYS) / sizeof(ADD_KEYS[0]));
    if (status != ST_OK) {
        return status;
    }
    const char *piece_id = NULL;
    int64_t x, y, value, cost;
    Kind kind;
    status = lex_id_arg(line, "id", &piece_id);
    if (status == ST_OK) {
        status = lex_int_arg(line, "x", 0, engine->rows - 1, &x);
    }
    if (status == ST_OK) {
        status = lex_int_arg(line, "y", 0, engine->cols - 1, &y);
    }
    if (status == ST_OK) {
        status = lex_int_arg(line, "value", 1, 999, &value);
    }
    if (status == ST_OK) {
        status = lex_int_arg(line, "cost", 1, 200, &cost);
    }
    if (status == ST_OK) {
        status = lex_kind_arg(line, "kind", &kind);
    }
    if (status != ST_OK) {
        return status;
    }
    Piece piece;
    status = dom_make_piece(piece_id, (int)x, (int)y, (int)value, (int)cost,
                            kind, &piece);
    if (status == ST_OK) {
        status = dom_check_invariants(&piece, engine->rows, engine->cols);
    }
    if (status == ST_OK) {
        status = reg_add(&engine->registry, &piece);
    }
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->journal, "ADD", piece_id, engine->moves);
    fprintf(out, "OK ADD id=%s x=%lld y=%lld value=%lld cost=%lld kind=%s "
            "points=%lld status=STAGED\n", piece_id, (long long)x,
            (long long)y, (long long)value, (long long)cost,
            dom_kind_text(kind), (long long)dom_points(&piece));
    return ST_OK;
}

StatusCode ops_play(Engine *engine, const LexLine *line, FILE *out) {
    StatusCode status = require_init(engine);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_exact(
        line, PLAY_KEYS, sizeof(PLAY_KEYS) / sizeof(PLAY_KEYS[0]));
    if (status != ST_OK) {
        return status;
    }
    const char *piece_id = NULL;
    status = lex_id_arg(line, "id", &piece_id);
    if (status != ST_OK) {
        return status;
    }
    Piece *piece = reg_find(&engine->registry, piece_id);
    if (piece == NULL) {
        return ST_NOT_FOUND;
    }
    if (piece->status != PIECE_STAGED) {
        return ST_STATE;
    }
    if (reg_cell_owner(&engine->registry, piece->x, piece->y)) {
        return ST_OCCUPIED;
    }
    if ((int64_t)piece->cost > engine->remaining) {
        return ST_BUDGET;
    }
    Snapshot frame;
    snprintf(frame.piece_id, sizeof(frame.piece_id), "%s", piece->id);
    frame.budget_remaining = engine->remaining;
    frame.score = engine->score;
    frame.moves = engine->moves;
    status = jrn_push(&engine->journal, &frame);
    if (status != ST_OK) {
        return status;
    }
    reg_reserve(&engine->registry, piece);
    engine->remaining -= piece->cost;
    engine->score += dom_points(piece);
    ++engine->moves;
    piece->played_tick = engine->moves;
    jrn_record(&engine->journal, "PLAY", piece->id, engine->moves);
    fprintf(out, "OK PLAY id=%s tick=%d score=%lld budget_remaining=%lld\n",
            piece->id, engine->moves, (long long)engine->score,
            (long long)engine->remaining);
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, const LexLine *line, FILE *out) {
    StatusCode status = require_init(engine);
    if (status == ST_OK) {
        status = lex_reject_args(line);
    }
    if (status != ST_OK) {
        return status;
    }
    Snapshot frame;
    if (!jrn_pop(&engine->journal, &frame)) {
        return ST_EMPTY;
    }
    Piece *piece = reg_find(&engine->registry, frame.piece_id);
    if (piece == NULL) {
        return ST_EMPTY;
    }
    reg_release(&engine->registry, piece);
    engine->remaining = frame.budget_remaining;
    engine->score = frame.score;
    engine->moves = frame.moves;
    jrn_record(&engine->journal, "UNDO", piece->id, engine->moves);
    fprintf(out, "OK UNDO id=%s tick=%d score=%lld budget_remaining=%lld\n",
            piece->id, engine->moves, (long long)engine->score,
            (long long)engine->remaining);
    return ST_OK;
}

StatusCode ops_eval(Engine *engine, const LexLine *line, FILE *out) {
    StatusCode status = require_init(engine);
    if (status == ST_OK) {
        status = lex_reject_args(line);
    }
    if (status != ST_OK) {
        return status;
    }
    EvalResult result = met_eval_state(engine);
    met_print_eval(&result, out);
    return ST_OK;
}

StatusCode ops_query(Engine *engine, const LexLine *line, FILE *out) {
    StatusCode status = require_init(engine);
    if (status != ST_OK) {
        return status;
    }
    QueryOptions options;
    status = srch_parse_query(line, &options);
    if (status != ST_OK) {
        return status;
    }
    const Piece *selected[MAX_PIECES];
    size_t count = srch_run(&engine->registry, &options, selected,
                            MAX_PIECES);
    fprintf(out, "RESULT count=%zu\n", count);
    for (size_t i = 0; i < count; ++i) {
        const Piece *piece = selected[i];
        fprintf(out, "PIECE id=%s x=%d y=%d value=%d cost=%d kind=%s "
                "status=%s points=%lld\n", piece->id, piece->x, piece->y,
                piece->value, piece->cost, dom_kind_text(piece->kind),
                dom_status_text(piece->status),
                (long long)dom_points(piece));
    }
    return ST_OK;
}

StatusCode ops_stats(Engine *engine, const LexLine *line, FILE *out) {
    StatusCode status = require_init(engine);
    if (status == ST_OK) {
        status = lex_reject_args(line);
    }
    if (status != ST_OK) {
        return status;
    }
    StatsResult result = met_stats_state(engine);
    met_print_stats(&result, out);
    return ST_OK;
}
