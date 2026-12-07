#include "common.h"

static const char *const INIT_KEYS[] = {"level", "rows", "cols"};
static const char *const MOVE_KEYS[] = {"d"};
static const char *const UNDO_KEYS[] = {"n"};

void ops_init(OperationEngine *engine) {
    memset(engine, 0, sizeof(*engine));
}

StatusCode ops_handle_init(OperationEngine *engine, const KeyValues *kv) {
    int64_t level = DEFAULT_LEVEL;
    int64_t rows = DEFAULT_SIZE;
    int64_t cols = DEFAULT_SIZE;
    Registry *reg = &engine->registry;
    if (lex_reject_unknown(kv, INIT_KEYS, 3)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (lex_has_key(kv, "level") &&
        !lex_parse_int(lex_get(kv, "level"), LEVEL_MIN, LEVEL_MAX, &level)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (lex_has_key(kv, "rows") &&
        !lex_parse_int(lex_get(kv, "rows"), SIZE_LOWER, SIZE_UPPER, &rows)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (lex_has_key(kv, "cols") &&
        !lex_parse_int(lex_get(kv, "cols"), SIZE_LOWER, SIZE_UPPER, &cols)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (dom_validate_board(level, rows, cols) != ST_OK) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (reg->ready && (reg->steps > 0 || reg->stars > 0)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    reg_reset(reg, (int)level, (int)rows, (int)cols);
    jrn_clear(&engine->journal);
    printf("OK INIT level=%" PRId64 " rows=%" PRId64 " cols=%" PRId64
           " walls=%" PRId64 " stars=%" PRId64 "\n",
           level, rows, cols, reg->wall_total, reg->star_total);
    return ST_OK;
}

StatusCode ops_handle_move(OperationEngine *engine, const KeyValues *kv) {
    Registry *reg = &engine->registry;
    const char *raw;
    char direction[VALUE_LENGTH];
    size_t i;
    int dr = 0;
    int dc = 0;
    int target_row;
    int target_col;
    int exit_row = 0;
    int exit_col = 0;
    if (lex_reject_unknown(kv, MOVE_KEYS, 1)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (!reg->ready) {
        lex_emit_error("NO_INIT");
        return ST_EMPTY;
    }
    if (reg->finished) {
        lex_emit_error("FINISHED");
        return ST_EMPTY;
    }
    raw = lex_get(kv, "d");
    if (raw == NULL) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    strncpy(direction, raw, VALUE_LENGTH - 1);
    direction[VALUE_LENGTH - 1] = '\0';
    for (i = 0; direction[i] != '\0'; i += 1) {
        direction[i] = (char)toupper((unsigned char)direction[i]);
    }
    if (!dom_direction(direction, &dr, &dc)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    target_row = reg->row + dr;
    target_col = reg->col + dc;
    if (!dom_in_bounds(reg->rows, reg->cols, target_row, target_col)) {
        lex_emit_error("BOUNDS");
        return ST_BAD_ARG;
    }
    if (reg_is_wall(reg, target_row, target_col)) {
        lex_emit_error("WALL");
        return ST_BAD_ARG;
    }
    jrn_record_move(&engine->journal, reg->row, reg->col, reg->steps,
                    reg->finished);
    reg->row = target_row;
    reg->col = target_col;
    reg->steps += 1;
    reg->moves += 1;
    dom_exit_cell(reg->rows, reg->cols, &exit_row, &exit_col);
    if (target_row == exit_row && target_col == exit_col) {
        reg->finished = true;
    }
    printf("OK MOVE at=%d,%d steps=%" PRId64 " star=%d\n",
           target_row, target_col, reg->steps,
           reg_has_star(reg, target_row, target_col) ? 1 : 0);
    return ST_OK;
}

StatusCode ops_handle_collect(OperationEngine *engine, const KeyValues *kv) {
    Registry *reg = &engine->registry;
    int64_t distance;
    if (kv->count != 0) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (!reg->ready) {
        lex_emit_error("NO_INIT");
        return ST_EMPTY;
    }
    if (reg->finished) {
        lex_emit_error("FINISHED");
        return ST_EMPTY;
    }
    if (!reg_has_star(reg, reg->row, reg->col)) {
        lex_emit_error("NO_STAR");
        return ST_NOT_FOUND;
    }
    distance = dom_manhattan(0, 0, reg->row, reg->col);
    jrn_record_collect(&engine->journal, reg->row, reg->col, reg->stars,
                       distance);
    reg_take_star(reg, reg->row, reg->col);
    reg->stars += 1;
    reg->collects += 1;
    if (reg->distance_count < MAX_STARS) {
        reg->distances[reg->distance_count] = distance;
        reg->distance_count += 1;
    }
    printf("OK COLLECT stars=%" PRId64 " total=%" PRId64 "\n",
           reg->stars, reg->star_total);
    return ST_OK;
}

StatusCode ops_handle_undo(OperationEngine *engine, const KeyValues *kv) {
    Registry *reg = &engine->registry;
    int64_t count = 0;
    int64_t i;
    Event entry;
    if (lex_reject_unknown(kv, UNDO_KEYS, 1)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (!reg->ready) {
        lex_emit_error("NO_INIT");
        return ST_EMPTY;
    }
    if (!lex_has_key(kv, "n") ||
        !lex_parse_int(lex_get(kv, "n"), 1, 2000, &count)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (count > (int64_t)jrn_size(&engine->journal)) {
        lex_emit_error("UNDO_RANGE");
        return ST_BAD_ARG;
    }
    for (i = 0; i < count; i += 1) {
        if (jrn_pop_last(&engine->journal, &entry)) {
            ops_replay(engine, &entry);
        }
    }
    reg->undos += 1;
    printf("OK UNDO steps=%" PRId64 " undone=%" PRId64 "\n",
           reg->steps, count);
    return ST_OK;
}

void ops_replay(OperationEngine *engine, const Event *entry) {
    Registry *reg = &engine->registry;
    if (entry->kind == EVENT_COLLECT) {
        reg->stars = entry->stars;
        reg->collects -= 1;
        reg_put_star(reg, entry->row, entry->col);
        if (reg->distance_count > 0) {
            reg->distance_count -= 1;
        }
        return;
    }
    reg->row = entry->row;
    reg->col = entry->col;
    reg->steps = entry->steps;
    reg->finished = entry->finished;
    reg->moves -= 1;
}
