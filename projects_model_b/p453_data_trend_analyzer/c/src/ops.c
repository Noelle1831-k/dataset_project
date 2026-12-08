#include "common.h"

static void set_error(char *out, size_t cap, const char *text) {
    snprintf(out, cap, "%s", text);
}

StatusCode ops_register(Engine *engine, const char *ident, const char *label,
                        char *out, size_t cap) {
    if (!lex_valid_name(ident)) {
        set_error(out, cap, "ERR ID");
        return ST_BAD_ID;
    }
    if (!lex_valid_label(label)) {
        set_error(out, cap, "ERR LABEL");
        return ST_BAD_LABEL;
    }
    if (reg_find(&engine->reg, ident) != NULL) {
        set_error(out, cap, "ERR DUP");
        return ST_DUP;
    }
    if (reg_create(&engine->reg, ident, label) == NULL) {
        set_error(out, cap, "ERR FULL");
        return ST_FULL;
    }
    if (!jrn_record(&engine->journal, "REGISTER", ident, 0, 0, label)) {
        set_error(out, cap, "ERR FULL");
        return ST_FULL;
    }
    snprintf(out, cap, "OK REGISTER id=%s", ident);
    return ST_OK;
}

StatusCode ops_append(Engine *engine, const char *ident, int64_t period,
                      int64_t value, char *out, size_t cap) {
    Series *series = reg_find(&engine->reg, ident);
    if (series == NULL) {
        set_error(out, cap, "ERR NOTFOUND");
        return ST_NOT_FOUND;
    }
    if (!dom_can_append(series, period)) {
        set_error(out, cap, "ERR ORDER");
        return ST_ORDER;
    }
    if (engine->journal.count >= MAX_JOURNAL) {
        set_error(out, cap, "ERR FULL");
        return ST_FULL;
    }
    dom_append(series, period, value);
    jrn_record(&engine->journal, "APPEND", ident, period, value, "");
    snprintf(out, cap, "OK APPEND id=%s period=%" PRId64 " value=%" PRId64
             " count=%d", ident, period, value, series->npoints);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const char *ident, bool has_period,
                      int64_t period, char *out, size_t cap) {
    Series *series = reg_find(&engine->reg, ident);
    if (series == NULL) {
        set_error(out, cap, "ERR NOTFOUND");
        return ST_NOT_FOUND;
    }
    if (!has_period) {
        if (!reg_remove(&engine->reg, ident)) {
            set_error(out, cap, "ERR NOTFOUND");
            return ST_NOT_FOUND;
        }
        jrn_record(&engine->journal, "REMOVE_SERIES", ident, 0, 0, "");
        snprintf(out, cap, "OK REMOVE id=%s scope=series", ident);
        return ST_OK;
    }
    if (dom_remove_point(series, period) != ST_OK) {
        set_error(out, cap, "ERR NOTFOUND");
        return ST_NOT_FOUND;
    }
    jrn_record(&engine->journal, "REMOVE_POINT", ident, period, 0, "");
    snprintf(out, cap, "OK REMOVE id=%s period=%" PRId64 " remaining=%d",
             ident, period, series->npoints);
    return ST_OK;
}

StatusCode ops_trend(Engine *engine, const char *ident, int64_t window,
                     char *out, size_t cap) {
    Series *series = reg_find(&engine->reg, ident);
    if (series == NULL) {
        set_error(out, cap, "ERR NOTFOUND");
        return ST_NOT_FOUND;
    }
    int start = dom_window_start(series, window);
    int count = series->npoints - start;
    if (count < 2) {
        set_error(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    Point first = series->points[start];
    Point last = series->points[series->npoints - 1];
    int64_t delta = last.value - first.value;
    int64_t span = last.period - first.period;
    if (span <= 0) {
        set_error(out, cap, "ERR RANGE");
        return ST_RANGE;
    }
    int64_t magnitude = (delta < 0 ? -delta : delta) * 10000 / span;
    int64_t slope = delta >= 0 ? magnitude : -magnitude;
    const char *direction = delta > 0 ? "up" : (delta < 0 ? "down" : "flat");
    snprintf(out, cap, "OK TREND id=%s n=%d first=%" PRId64 ":%" PRId64
             " last=%" PRId64 ":%" PRId64 " delta=%" PRId64
             " span=%" PRId64 " slope_bp=%" PRId64 " direction=%s",
             ident, count, first.period, first.value, last.period, last.value,
             delta, span, slope, direction);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, int64_t steps, char *out, size_t cap) {
    int64_t actual = jrn_trim(&engine->journal, steps);
    reg_clear(&engine->reg);
    jrn_replay(&engine->journal, &engine->reg);
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " remaining=%d series=%d",
             actual, jrn_depth(&engine->journal), reg_count(&engine->reg));
    return ST_OK;
}
