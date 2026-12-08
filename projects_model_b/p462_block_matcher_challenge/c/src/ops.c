#include "common.h"

void ops_init(OpsEngine *engine) {
    memset(&engine->registry, 0, sizeof(engine->registry));
    jrn_init(&engine->journal);
}

void ops_free(OpsEngine *engine) {
    reg_free(&engine->registry);
    jrn_clear(&engine->journal);
}

static StatusCode decode_values(const char *const names[], int count,
                                const int64_t low[], const int64_t high[],
                                char *tokens[], int total, int64_t values[]) {
    LexFields fields;
    StatusCode status = lex_decode_fields(tokens, 1, total, &fields);
    if (status != ST_OK) {
        return status;
    }
    const char *raw[LEX_FIELD_MAX];
    status = lex_require(&fields, names, count, raw);
    if (status != ST_OK) {
        return status;
    }
    for (int index = 0; index < count; index++) {
        status = lex_int(raw[index], low[index], high[index], &values[index]);
        if (status != ST_OK) {
            return status;
        }
    }
    return ST_OK;
}

StatusCode ops_initialize(OpsEngine *engine, char *tokens[], int total,
                          char *out, size_t capacity) {
    const char *names[] = {"size", "colors", "moves", "target", "seed"};
    const int64_t low[] = {3, 2, 1, 1, 0};
    const int64_t high[] = {9, 6, 99, 999, 65535};
    int64_t values[5];
    StatusCode status = decode_values(names, 5, low, high, tokens, total, values);
    if (status != ST_OK) {
        return status;
    }
    status = reg_reset(&engine->registry, (int)values[0], (int)values[1],
                       values[2], values[3], values[4]);
    if (status != ST_OK) {
        return status;
    }
    jrn_clear(&engine->journal);
    snprintf(out, capacity,
             "OK INIT size=%" PRId64 " colors=%" PRId64 " moves=%" PRId64
             " target=%" PRId64 " seed=%" PRId64,
             values[0], values[1], values[2], values[3], values[4]);
    return ST_OK;
}

StatusCode ops_swap(OpsEngine *engine, char *tokens[], int total,
                    char *out, size_t capacity) {
    if (!engine->registry.has_game) {
        return ST_NO_GAME;
    }
    if (engine->registry.status != GS_ACTIVE) {
        return ST_GAME_OVER;
    }
    const char *names[] = {"r1", "c1", "r2", "c2"};
    const int64_t low[] = {0, 0, 0, 0};
    const int64_t high[] = {99, 99, 99, 99};
    int64_t values[4];
    StatusCode status = decode_values(names, 4, low, high, tokens, total, values);
    if (status != ST_OK) {
        return status;
    }
    int r1 = (int)values[0];
    int c1 = (int)values[1];
    int r2 = (int)values[2];
    int c2 = (int)values[3];
    if (!reg_in_bounds(&engine->registry, r1, c1) ||
        !reg_in_bounds(&engine->registry, r2, c2)) {
        return ST_BOUNDS;
    }
    if (!reg_adjacent(r1, c1, r2, c2)) {
        return ST_ADJACENCY;
    }

    RegSnapshot snapshot;
    status = reg_snapshot(&engine->registry, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    DomBoard trial;
    status = dom_board_from_state(&trial, engine->registry.board.size,
                                  engine->registry.board.colors,
                                  engine->registry.board.rng.state,
                                  engine->registry.board.grid);
    if (status != ST_OK) {
        reg_snapshot_free(&snapshot);
        return status;
    }
    dom_swap(&trial, r1, c1, r2, c2);
    int marks[DOM_MAX_CELLS];
    int mark_count = dom_find_matches(&trial, marks, DOM_MAX_CELLS);
    if (mark_count == 0) {
        dom_board_free(&trial);
        reg_snapshot_free(&snapshot);
        return ST_NO_MATCH;
    }
    status = reg_adopt(&engine->registry, &trial);
    dom_board_free(&trial);
    if (status != ST_OK) {
        reg_snapshot_free(&snapshot);
        return status;
    }
    DomResult result;
    dom_resolve(&engine->registry.board, true, &result);
    engine->registry.score += result.gain;
    engine->registry.cleared += result.cleared;
    if (result.combo > engine->registry.max_combo) {
        engine->registry.max_combo = result.combo;
    }
    engine->registry.moves_left--;
    if (engine->registry.cleared >= engine->registry.target) {
        engine->registry.status = GS_WON;
    } else if (engine->registry.moves_left == 0) {
        engine->registry.status = GS_LOST;
    } else {
        engine->registry.status = GS_ACTIVE;
    }
    JrnEntry entry = jrn_build_entry(
        (int64_t)jrn_count(&engine->journal) + 1, r1, c1, r2, c2,
        result.gain, result.combo, engine->registry.score);
    status = jrn_push(&engine->journal, &snapshot, &entry);
    if (status != ST_OK) {
        reg_snapshot_free(&snapshot);
        return status;
    }
    snprintf(out, capacity,
             "OK SWAP gain=%" PRId64 " combo=%" PRId64 " score=%" PRId64
             " cleared=%" PRId64 " moves_left=%" PRId64 " status=%s",
             result.gain, result.combo, engine->registry.score,
             engine->registry.cleared, engine->registry.moves_left,
             dom_status_text(engine->registry.status));
    return ST_OK;
}

StatusCode ops_undo(OpsEngine *engine, char *tokens[], int total,
                    char *out, size_t capacity) {
    (void)tokens;
    if (!engine->registry.has_game) {
        return ST_NO_GAME;
    }
    StatusCode status = lex_no_extra(total, 1);
    if (status != ST_OK) {
        return status;
    }
    if (!jrn_can_undo(&engine->journal)) {
        return ST_UNDO_EMPTY;
    }
    RegSnapshot state;
    JrnEntry entry;
    status = jrn_pop(&engine->journal, &state, &entry);
    (void)entry;
    if (status != ST_OK) {
        return status;
    }
    status = reg_restore(&engine->registry, &state);
    reg_snapshot_free(&state);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, capacity,
             "OK UNDO moves_left=%" PRId64 " score=%" PRId64
             " cleared=%" PRId64 " status=%s history=%zu",
             engine->registry.moves_left, engine->registry.score,
             engine->registry.cleared,
             dom_status_text(engine->registry.status),
             jrn_count(&engine->journal));
    return ST_OK;
}

StatusCode ops_filter_color(OpsEngine *engine, char *tokens[], int total,
                            char *out, size_t capacity) {
    if (!engine->registry.has_game) {
        return ST_NO_GAME;
    }
    LexFields fields;
    StatusCode status = lex_decode_fields(tokens, 1, total, &fields);
    if (status != ST_OK) {
        return status;
    }
    const char *raw[1];
    status = lex_require(&fields, (const char *const[]){"color"}, 1, raw);
    if (status != ST_OK) {
        return status;
    }
    int64_t color_value;
    status = lex_int(raw[0], 0, 99, &color_value);
    if (status != ST_OK) {
        return status;
    }
    int color = (int)color_value;
    if (color >= engine->registry.board.colors) {
        return ST_COLOR;
    }
    int rows[DOM_MAX_CELLS];
    int cols[DOM_MAX_CELLS];
    int count = srch_select_color(&engine->registry, color, rows, cols,
                                  DOM_MAX_CELLS);
    char body[512];
    size_t used = 0;
    body[0] = '\0';
    for (int index = 0; index < count; index++) {
        int written = snprintf(body + used, sizeof(body) - used,
                               "%s%d,%d", index == 0 ? "" : ";",
                               rows[index], cols[index]);
        if (written < 0 || (size_t)written >= sizeof(body) - used) {
            break;
        }
        used += (size_t)written;
    }
    if (count == 0) {
        snprintf(body, sizeof(body), "-");
    }
    snprintf(out, capacity, "OK FILTER color=%d count=%d cells=%s",
             color, count, body);
    return ST_OK;
}

StatusCode ops_history(OpsEngine *engine, char *tokens[], int total,
                       char *out, size_t capacity) {
    (void)tokens;
    if (!engine->registry.has_game) {
        return ST_NO_GAME;
    }
    StatusCode status = lex_no_extra(total, 1);
    if (status != ST_OK) {
        return status;
    }
    JrnEntry entry;
    char last[160];
    if (jrn_last(&engine->journal, &entry) == ST_OK) {
        jrn_render_last(&entry, last, sizeof(last));
    } else {
        snprintf(last, sizeof(last), "-");
    }
    snprintf(out, capacity, "OK HISTORY count=%zu last=%s",
             jrn_count(&engine->journal), last);
    return ST_OK;
}
