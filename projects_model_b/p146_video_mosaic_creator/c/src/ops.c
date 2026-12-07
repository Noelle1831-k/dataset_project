#include "common.h"

void ops_register(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out) {
    char id[ID_MAX_LEN + 1];
    char tag[TAG_MAX_LEN + 1];
    int64_t duration = 0;
    int64_t motion = 0;
    Snapshot snap;
    Clip clip;
    if (ntok != 4) {
        met_emit(out, "ERR ARGS");
        return;
    }
    if (!lex_decode_id(tokens[0], id) || !lex_decode_int(tokens[1], &duration) ||
        !lex_decode_int(tokens[2], &motion) || !lex_decode_tag(tokens[3], tag)) {
        met_emit(out, "ERR SYNTAX");
        return;
    }
    if (!lex_in_range(duration, MIN_DURATION_MS, MAX_DURATION_MS) ||
        !lex_in_range(motion, MIN_MOTION, MAX_MOTION)) {
        met_emit(out, "ERR RANGE");
        return;
    }
    if (reg_find_clip(eng->reg, id) != NULL) {
        met_emit(out, "ERR DUPLICATE");
        return;
    }
    if (reg_clip_count(eng->reg) >= MAX_CLIPS) {
        met_emit(out, "ERR LIMIT");
        return;
    }
    reg_snapshot(eng->reg, &snap);
    if (jrn_record(eng->jrn, &snap) != ST_OK) {
        met_emit(out, "ERR LIMIT");
        return;
    }
    clip = dom_make_clip(id, duration, motion, tag);
    reg_add_clip(eng->reg, clip);
    met_emit(out, "OK REGISTER id=%s clips=%d", id, reg_clip_count(eng->reg));
    if (motion >= ALERT_MOTION) {
        met_emit(out, "ALERT HIGH_MOTION id=%s motion=%" PRId64 " band=%s", id, motion,
                 dom_motion_band(motion));
    }
}

void ops_remove(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out) {
    char id[ID_MAX_LEN + 1];
    Snapshot snap;
    if (ntok != 1) {
        met_emit(out, "ERR ARGS");
        return;
    }
    if (!lex_decode_id(tokens[0], id)) {
        met_emit(out, "ERR SYNTAX");
        return;
    }
    if (reg_find_clip(eng->reg, id) == NULL) {
        met_emit(out, "ERR NOT_FOUND");
        return;
    }
    reg_snapshot(eng->reg, &snap);
    jrn_record(eng->jrn, &snap);
    reg_drop_clip(eng->reg, id);
    met_emit(out, "OK REMOVE id=%s clips=%d cells=%d", id, reg_clip_count(eng->reg),
             reg_cell_count(eng->reg));
}

void ops_grid(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out) {
    int64_t rows = 0;
    int64_t cols = 0;
    Snapshot snap;
    int dropped;
    if (ntok != 2) {
        met_emit(out, "ERR ARGS");
        return;
    }
    if (!lex_decode_int(tokens[0], &rows) || !lex_decode_int(tokens[1], &cols)) {
        met_emit(out, "ERR SYNTAX");
        return;
    }
    if (!dom_fits_grid(rows, cols)) {
        met_emit(out, "ERR RANGE");
        return;
    }
    reg_snapshot(eng->reg, &snap);
    jrn_record(eng->jrn, &snap);
    dropped = reg_resize(eng->reg, rows, cols);
    met_emit(out, "OK GRID rows=%" PRId64 " cols=%" PRId64 " cells=%" PRId64 " filled=%d dropped=%d",
             rows, cols, reg_capacity(eng->reg), reg_cell_count(eng->reg), dropped);
}

void ops_layer(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out) {
    int64_t index = 0;
    char id[ID_MAX_LEN + 1];
    Snapshot snap;
    int previous = -1;
    int moved;
    if (ntok != 2) {
        met_emit(out, "ERR ARGS");
        return;
    }
    if (!lex_decode_int(tokens[0], &index) || !lex_decode_id(tokens[1], id)) {
        met_emit(out, "ERR SYNTAX");
        return;
    }
    if (index >= reg_capacity(eng->reg)) {
        met_emit(out, "ERR RANGE");
        return;
    }
    if (reg_find_clip(eng->reg, id) == NULL) {
        met_emit(out, "ERR NOT_FOUND");
        return;
    }
    reg_snapshot(eng->reg, &snap);
    jrn_record(eng->jrn, &snap);
    reg_place(eng->reg, (int)index, id, &previous);
    moved = (previous >= 0 && previous != (int)index) ? 1 : 0;
    met_emit(out, "OK LAYER cell=%" PRId64 " id=%s filled=%d moved=%d", index, id,
             reg_cell_count(eng->reg), moved);
}

void ops_filter(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out) {
    int64_t floor = 0;
    char tag[TAG_MAX_LEN + 1];
    const Clip *found[MAX_CLIPS];
    int count;
    int i;
    if (ntok != 2) {
        met_emit(out, "ERR ARGS");
        return;
    }
    if (!lex_decode_int(tokens[0], &floor)) {
        met_emit(out, "ERR SYNTAX");
        return;
    }
    if (!lex_in_range(floor, MIN_MOTION, MAX_MOTION)) {
        met_emit(out, "ERR RANGE");
        return;
    }
    if (strcmp(tokens[1], TAG_ANY) == 0) {
        snprintf(tag, sizeof(tag), "%s", TAG_ANY);
    } else if (!lex_decode_tag(tokens[1], tag)) {
        met_emit(out, "ERR SYNTAX");
        return;
    }
    count = srch_filter(eng->reg, floor, tag, found, MAX_CLIPS);
    if (count == 0) {
        met_emit(out, "EMPTY FILTER min_motion=%" PRId64 " tag=%s matched=0", floor, tag);
        return;
    }
    met_format_filter(out, floor, tag, count);
    for (i = 0; i < count; i += 1) {
        met_format_match(out, found[i], reg_cell_of(eng->reg, found[i]->id));
    }
}

void ops_render(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out) {
    int64_t speed = 0;
    Effect rows[MAX_CELLS];
    Effect top[3];
    RenderStats stats;
    int count;
    int limit;
    int i;
    if (ntok != 1) {
        met_emit(out, "ERR ARGS");
        return;
    }
    if (!lex_decode_int(tokens[0], &speed)) {
        met_emit(out, "ERR SYNTAX");
        return;
    }
    if (!lex_in_range(speed, MIN_SPEED_BP, MAX_SPEED_BP)) {
        met_emit(out, "ERR RANGE");
        return;
    }
    if (reg_cell_count(eng->reg) == 0) {
        met_emit(out, "ERR EMPTY");
        return;
    }
    count = srch_effects(eng->reg, speed, rows, MAX_CELLS);
    met_summarize(rows, count, reg_capacity(eng->reg), &stats);
    met_format_render(out, &stats, speed);
    limit = srch_top(rows, count, top, 3);
    for (i = 0; i < limit; i += 1) {
        met_format_top(out, i + 1, &top[i]);
    }
}

void ops_rollback(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out) {
    int64_t steps = 0;
    Snapshot snap;
    if (ntok != 1) {
        met_emit(out, "ERR ARGS");
        return;
    }
    if (!lex_decode_int(tokens[0], &steps)) {
        met_emit(out, "ERR SYNTAX");
        return;
    }
    if (steps < 1) {
        met_emit(out, "ERR RANGE");
        return;
    }
    if (steps > (int64_t)jrn_depth(eng->jrn)) {
        met_emit(out, "ERR EMPTY");
        return;
    }
    if (jrn_rollback(eng->jrn, (int)steps, &snap) != ST_OK) {
        met_emit(out, "ERR EMPTY");
        return;
    }
    reg_restore(eng->reg, &snap);
    met_emit(out, "OK ROLLBACK steps=%" PRId64 " depth=%d clips=%d cells=%d", steps,
             jrn_depth(eng->jrn), reg_clip_count(eng->reg), reg_cell_count(eng->reg));
}
