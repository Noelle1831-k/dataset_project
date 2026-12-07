#include "common.h"
#include <stdarg.h>

static void appendf(OutBuf *out, const char *format, ...) {
    char buffer[512];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    ob_append(out, buffer);
}

static void emit_status(OutBuf *out, StatusCode status) {
    appendf(out, "%s\n", dom_status_text(status));
}

static const char *SEX_VALUES[] = {"M", "F", "X"};

static bool valid_sex(const char *value) {
    for (int index = 0; index < 3; ++index) {
        if (strcmp(value, SEX_VALUES[index]) == 0) {
            return true;
        }
    }
    return false;
}

static StatusCode run_register(Ops *ops, const LexLine *line, OutBuf *out) {
    static const char *required[] = {"id", "name", "age", "sex"};
    StatusCode status = lex_validate_keys(line, required, 4, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    const char *id = lex_field(line, "id");
    const char *name = lex_field(line, "name");
    if (!lex_is_identifier(id, 16) || !lex_is_identifier(name, 24)) {
        return ST_BAD_ARG;
    }
    int64_t age_value = 0;
    if (!lex_decode_int(lex_field(line, "age"), &age_value)) {
        return ST_SYNTAX;
    }
    if (age_value < 0 || age_value > 120) {
        return ST_RANGE;
    }
    if (!valid_sex(lex_field(line, "sex"))) {
        return ST_BAD_ARG;
    }
    if (reg_has(ops->registry, id)) {
        return ST_EXISTS;
    }
    if (reg_count(ops->registry) >= P404_MAX_USERS) {
        return ST_FULL;
    }
    User user;
    dom_init_user(&user, id, name, (int)age_value, lex_field(line, "sex"));
    if (!jrn_capture(ops->journal)) {
        return ST_FULL;
    }
    status = reg_add(ops->registry, &user);
    if (status != ST_OK) {
        return status;
    }
    appendf(out, "OK REGISTER id=%s\n", id);
    return ST_OK;
}

static StatusCode run_log(Ops *ops, const LexLine *line, OutBuf *out) {
    static const char *required[] = {"id", "metric", "value"};
    StatusCode status = lex_validate_keys(line, required, 3, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    const char *id = lex_field(line, "id");
    const char *metric_name = lex_field(line, "metric");
    if (!lex_is_identifier(id, 16)) {
        return ST_BAD_ARG;
    }
    MetricId metric = dom_metric_parse(metric_name);
    int64_t value = 0;
    if (!lex_decode_int(lex_field(line, "value"), &value)) {
        return ST_SYNTAX;
    }
    status = dom_check_metric(metric, value);
    if (status != ST_OK) {
        return status;
    }
    User *user = reg_find(ops->registry, id);
    if (user == NULL) {
        return ST_NOT_FOUND;
    }
    if (user->nrecords >= P404_MAX_RECORDS) {
        return ST_FULL;
    }
    if (!jrn_capture(ops->journal)) {
        return ST_FULL;
    }
    status = dom_add_record(user, metric, value);
    if (status != ST_OK) {
        return status;
    }
    appendf(out, "OK LOG id=%s metric=%s value=%" PRId64 "\n",
            id, metric_name, value);
    return ST_OK;
}

static StatusCode run_update(Ops *ops, const LexLine *line, OutBuf *out) {
    static const char *required[] = {"id", "metric", "value"};
    StatusCode status = lex_validate_keys(line, required, 3, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    const char *id = lex_field(line, "id");
    const char *metric_name = lex_field(line, "metric");
    if (!lex_is_identifier(id, 16)) {
        return ST_BAD_ARG;
    }
    MetricId metric = dom_metric_parse(metric_name);
    int64_t value = 0;
    if (!lex_decode_int(lex_field(line, "value"), &value)) {
        return ST_SYNTAX;
    }
    status = dom_check_metric(metric, value);
    if (status != ST_OK) {
        return status;
    }
    User *user = reg_find(ops->registry, id);
    if (user == NULL) {
        return ST_NOT_FOUND;
    }
    Record *record = dom_latest_record(user, metric);
    if (record == NULL) {
        return ST_NO_RECORD;
    }
    if (!jrn_capture(ops->journal)) {
        return ST_FULL;
    }
    record->value = value;
    appendf(out, "OK UPDATE id=%s metric=%s value=%" PRId64 "\n",
            id, metric_name, value);
    return ST_OK;
}

static StatusCode run_remove(Ops *ops, const LexLine *line, OutBuf *out) {
    static const char *required[] = {"id"};
    StatusCode status = lex_validate_keys(line, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    const char *id = lex_field(line, "id");
    if (!lex_is_identifier(id, 16)) {
        return ST_BAD_ARG;
    }
    if (!reg_has(ops->registry, id)) {
        return ST_NOT_FOUND;
    }
    if (!jrn_capture(ops->journal)) {
        return ST_FULL;
    }
    status = reg_remove(ops->registry, id);
    if (status != ST_OK) {
        return status;
    }
    appendf(out, "OK REMOVE id=%s\n", id);
    return ST_OK;
}

static StatusCode run_filter(Ops *ops, const LexLine *line, OutBuf *out) {
    static const char *required[] = {"metric", "min", "max"};
    static const char *optional[] = {"sort"};
    StatusCode status = lex_validate_keys(line, required, 3, optional, 1);
    if (status != ST_OK) {
        return status;
    }
    MetricId metric = dom_metric_parse(lex_field(line, "metric"));
    if (metric == MET_COUNT) {
        return ST_BAD_ARG;
    }
    int64_t low = 0;
    int64_t high = 0;
    if (!lex_decode_int(lex_field(line, "min"), &low) ||
        !lex_decode_int(lex_field(line, "max"), &high)) {
        return ST_SYNTAX;
    }
    if (low < dom_metric_low(metric) || high > dom_metric_high(metric) ||
        low > high) {
        return ST_RANGE;
    }
    const char *order = lex_field(line, "sort");
    if (order == NULL) {
        order = "asc";
    }
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return ST_BAD_ARG;
    }
    srch_filter(ops->registry, metric, low, high, order, out);
    return ST_OK;
}

static StatusCode run_leaderboard(Ops *ops, const LexLine *line, OutBuf *out) {
    static const char *required[] = {"metric"};
    static const char *optional[] = {"top"};
    StatusCode status = lex_validate_keys(line, required, 1, optional, 1);
    if (status != ST_OK) {
        return status;
    }
    MetricId metric = dom_metric_parse(lex_field(line, "metric"));
    if (metric == MET_COUNT) {
        return ST_BAD_ARG;
    }
    int64_t top = 3;
    const char *top_text = lex_field(line, "top");
    if (top_text != NULL && !lex_decode_int(top_text, &top)) {
        return ST_SYNTAX;
    }
    if (top < 1 || top > 10) {
        return ST_RANGE;
    }
    srch_leaderboard(ops->registry, metric, (int)top, out);
    return ST_OK;
}

static StatusCode run_report(Ops *ops, const LexLine *line, OutBuf *out) {
    static const char *required[] = {"id"};
    StatusCode status = lex_validate_keys(line, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    const char *id = lex_field(line, "id");
    if (!lex_is_identifier(id, 16)) {
        return ST_BAD_ARG;
    }
    const User *user = reg_find_const(ops->registry, id);
    if (user == NULL) {
        return ST_NOT_FOUND;
    }
    met_report(user, out);
    return ST_OK;
}

static StatusCode run_rollback(Ops *ops, const LexLine *line, OutBuf *out) {
    static const char *required[] = {"n"};
    StatusCode status = lex_validate_keys(line, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    if (!lex_decode_int(lex_field(line, "n"), &steps)) {
        return ST_SYNTAX;
    }
    if (steps < 1 || steps > P404_HISTORY) {
        return ST_RANGE;
    }
    if (!jrn_rollback(ops->journal, (int)steps)) {
        return ST_RANGE;
    }
    appendf(out, "OK ROLLBACK n=%" PRId64 " users=%d\n", steps,
            reg_count(ops->registry));
    return ST_OK;
}

void ops_init(Ops *ops, Registry *registry, Journal *journal) {
    ops->registry = registry;
    ops->journal = journal;
}

void ops_execute(Ops *ops, const LexLine *line, OutBuf *out) {
    StatusCode status = ST_SYNTAX;
    if (strcmp(line->command, "REGISTER") == 0) {
        status = run_register(ops, line, out);
    } else if (strcmp(line->command, "LOG") == 0) {
        status = run_log(ops, line, out);
    } else if (strcmp(line->command, "UPDATE") == 0) {
        status = run_update(ops, line, out);
    } else if (strcmp(line->command, "REMOVE") == 0) {
        status = run_remove(ops, line, out);
    } else if (strcmp(line->command, "FILTER") == 0) {
        status = run_filter(ops, line, out);
    } else if (strcmp(line->command, "LEADERBOARD") == 0) {
        status = run_leaderboard(ops, line, out);
    } else if (strcmp(line->command, "REPORT") == 0) {
        status = run_report(ops, line, out);
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        status = run_rollback(ops, line, out);
    }
    if (status != ST_OK) {
        emit_status(out, status);
    }
}
