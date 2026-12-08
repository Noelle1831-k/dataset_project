#include "common.h"

static const char *REG_ALLOWED[] = {"id", "label", NULL};
static const char *REG_REQUIRED[] = {"id", "label", NULL};
static const char *ING_ALLOWED[] = {"id", "value", NULL};
static const char *ING_REQUIRED[] = {"id", "value", NULL};
static const char *REV_ALLOWED[] = {"id", "point", "value", NULL};
static const char *REV_REQUIRED[] = {"id", "point", "value", NULL};
static const char *RBL_ALLOWED[] = {"steps", NULL};
static const char *RBL_REQUIRED[] = {"steps", NULL};

StatusCode ops_register(Registry *registry, Journal *journal,
                        const ParsedLine *line, Output *out) {
    StatusCode status = lex_require(line, REG_ALLOWED, REG_REQUIRED);
    Series series;
    if (status != ST_OK) {
        return status;
    }
    if (!dom_make_series(lex_get(line, "id"), lex_get(line, "label"), &series)) {
        return ST_BAD_ID;
    }
    status = reg_add(registry, &series);
    if (status != ST_OK) {
        return status;
    }
    jrn_record_register(journal, series.id);
    dom_out_add(out, "OK REGISTER id=%s label=%s", series.id, series.label);
    return ST_OK;
}

StatusCode ops_ingest(Registry *registry, Journal *journal,
                      const ParsedLine *line, Output *out) {
    StatusCode status = lex_require(line, ING_ALLOWED, ING_REQUIRED);
    const char *id;
    Series *series;
    int64_t value = 0;
    if (status != ST_OK) {
        return status;
    }
    id = lex_get(line, "id");
    if (!dom_valid_id(id)) {
        return ST_BAD_ID;
    }
    series = reg_find(registry, id);
    if (series == NULL) {
        return ST_NOT_FOUND;
    }
    status = lex_value(lex_get(line, "value"), &value);
    if (status != ST_OK) {
        return status;
    }
    if (!dom_append_value(series, value)) {
        return ST_LIMIT;
    }
    jrn_record_ingest(journal, series->id);
    dom_out_add(out, "OK INGEST id=%s n=%d value=%lld", series->id,
                (int)series->n, (long long)series->values[series->n - 1]);
    return ST_OK;
}

StatusCode ops_revise(Registry *registry, Journal *journal,
                      const ParsedLine *line, Output *out) {
    StatusCode status = lex_require(line, REV_ALLOWED, REV_REQUIRED);
    const char *id;
    Series *series;
    int64_t point = 0;
    int64_t value = 0;
    int64_t old_value;
    if (status != ST_OK) {
        return status;
    }
    id = lex_get(line, "id");
    if (!dom_valid_id(id)) {
        return ST_BAD_ID;
    }
    series = reg_find(registry, id);
    if (series == NULL) {
        return ST_NOT_FOUND;
    }
    if (series->n == 0) {
        return ST_EMPTY;
    }
    status = lex_int(lex_get(line, "point"), 1, MAX_POINTS, &point);
    if (status != ST_OK) {
        return status;
    }
    if (point > (int64_t)series->n) {
        return ST_RANGE;
    }
    status = lex_value(lex_get(line, "value"), &value);
    if (status != ST_OK) {
        return status;
    }
    old_value = series->values[point - 1];
    series->values[point - 1] = value;
    jrn_record_revise(journal, series->id, (int)(point - 1), old_value);
    dom_out_add(out, "OK REVISE id=%s point=%lld value=%lld n=%d", series->id,
                (long long)point, (long long)value, (int)series->n);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const ParsedLine *line, Output *out) {
    StatusCode status = lex_require(line, RBL_ALLOWED, RBL_REQUIRED);
    int steps = 0;
    if (status != ST_OK) {
        return status;
    }
    if (jrn_size(journal) == 0) {
        return ST_EMPTY;
    }
    status = lex_steps(lex_get(line, "steps"), &steps);
    if (status != ST_OK) {
        return status;
    }
    if ((size_t)steps > jrn_size(journal)) {
        return ST_RANGE;
    }
    (void)jrn_undo(journal, registry, (size_t)steps);
    dom_out_add(out, "OK ROLLBACK steps=%d undone=%d", steps, steps);
    return ST_OK;
}
