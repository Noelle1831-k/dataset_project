#include "common.h"

static bool key_allowed(const char *key, const char *const *allowed, int count) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(key, allowed[index]) == 0) return true;
    }
    return false;
}

static StatusCode check_keys(const Params *params, const char *const *required, int required_count,
                             const char *const *allowed, int allowed_count) {
    for (int index = 0; index < required_count; ++index) {
        if (lex_param(params, required[index]) == NULL) return ST_BAD_ARG;
    }
    for (int index = 0; index < params->count; ++index) {
        if (!key_allowed(params->items[index].key, allowed, allowed_count)) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode ops_register(Engine *engine, const Tokens *tokens, Output *output) {
    static const char *required[] = {"id", "metric", "baseline", "threshold"};
    static const char *allowed[] = {"id", "metric", "baseline", "threshold", "mode"};
    Params params;
    StatusCode status = lex_collect(tokens, &params);
    if (status != ST_OK) return status;
    status = check_keys(&params, required, 4, allowed, 5);
    if (status != ST_OK) return status;
    const char *id = lex_param(&params, "id");
    const char *metric = lex_param(&params, "metric");
    if (!lex_valid_name(id) || !lex_valid_name(metric)) return ST_BAD_ARG;
    i64 baseline = 0;
    i64 threshold = 0;
    status = lex_parse_int(lex_param(&params, "baseline"), -1000000000LL, 1000000000LL, &baseline);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_param(&params, "threshold"), 1, 1000000000LL, &threshold);
    if (status != ST_OK) return status;
    const char *mode_token = lex_param(&params, "mode");
    char mode[MODE_CAP];
    status = dom_parse_mode(mode_token == NULL ? "BOTH" : mode_token, mode);
    if (status != ST_OK) return status;
    Series series;
    status = dom_make(&series, id, metric, baseline, threshold, mode);
    if (status != ST_OK) return status;
    status = reg_add(&engine->registry, &series);
    dom_clear(&series);
    if (status != ST_OK) return status;
    status = jrn_record(&engine->journal, &engine->registry, "REGISTER");
    if (status != ST_OK) return status;
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "OK REGISTER id=%s metric=%s baseline=%" PRId64 " threshold=%" PRId64 " mode=%s",
             id, metric, baseline, threshold, mode);
    out_push(output, line);
    return ST_OK;
}

StatusCode ops_sample(Engine *engine, const Tokens *tokens, Output *output) {
    static const char *required[] = {"id", "value"};
    Params params;
    StatusCode status = lex_collect(tokens, &params);
    if (status != ST_OK) return status;
    status = check_keys(&params, required, 2, required, 2);
    if (status != ST_OK) return status;
    const char *id = lex_param(&params, "id");
    if (!lex_valid_name(id)) return ST_BAD_ARG;
    i64 value = 0;
    status = lex_parse_int(lex_param(&params, "value"), -1000000000LL, 1000000000LL, &value);
    if (status != ST_OK) return status;
    Series *series = reg_get(&engine->registry, id);
    if (series == NULL) return ST_NOT_FOUND;
    i64 score = 0;
    status = dom_absorb(series, value, &score);
    if (status != ST_OK) return status;
    status = jrn_record(&engine->journal, &engine->registry, "SAMPLE");
    if (status != ST_OK) return status;
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "SAMPLE id=%s value=%" PRId64 " score=%" PRId64 " status=%s alerts=%" PRId64,
             id, value, score, dom_status(score), series->alerts);
    out_push(output, line);
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const Tokens *tokens, Output *output) {
    static const char *required[] = {"id"};
    static const char *allowed[] = {"id", "metric", "baseline", "threshold", "mode"};
    Params params;
    StatusCode status = lex_collect(tokens, &params);
    if (status != ST_OK) return status;
    if (params.count == 0) return ST_BAD_ARG;
    status = check_keys(&params, required, 1, allowed, 5);
    if (status != ST_OK) return status;
    const char *id = lex_param(&params, "id");
    if (!lex_valid_name(id)) return ST_BAD_ARG;
    Series *series = reg_get(&engine->registry, id);
    if (series == NULL) return ST_NOT_FOUND;
    bool have_baseline = false, have_threshold = false, have_mode = false, have_metric = false;
    i64 baseline = 0, threshold = 0;
    char mode[MODE_CAP], metric[ID_CAP];
    const char *value = lex_param(&params, "metric");
    if (value != NULL) {
        if (!lex_valid_name(value)) return ST_BAD_ARG;
        snprintf(metric, ID_CAP, "%s", value);
        have_metric = true;
    }
    value = lex_param(&params, "baseline");
    if (value != NULL) {
        status = lex_parse_int(value, -1000000000LL, 1000000000LL, &baseline);
        if (status != ST_OK) return status;
        have_baseline = true;
    }
    value = lex_param(&params, "threshold");
    if (value != NULL) {
        status = lex_parse_int(value, 1, 1000000000LL, &threshold);
        if (status != ST_OK) return status;
        have_threshold = true;
    }
    value = lex_param(&params, "mode");
    if (value != NULL) {
        status = dom_parse_mode(value, mode);
        if (status != ST_OK) return status;
        have_mode = true;
    }
    if (!have_baseline && !have_threshold && !have_mode && !have_metric) return ST_BAD_ARG;
    if (have_metric) snprintf(series->metric, ID_CAP, "%s", metric);
    if (have_baseline) series->baseline = baseline;
    if (have_threshold) series->threshold = threshold;
    if (have_mode) snprintf(series->mode, MODE_CAP, "%s", mode);
    if (series->len > 0) series->score = dom_score(series->latest, series->baseline, series->threshold, series->mode);
    status = jrn_record(&engine->journal, &engine->registry, "UPDATE");
    if (status != ST_OK) return status;
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "OK UPDATE id=%s baseline=%" PRId64 " threshold=%" PRId64 " mode=%s",
             id, series->baseline, series->threshold, series->mode);
    out_push(output, line);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Tokens *tokens, Output *output) {
    static const char *required[] = {"id"};
    Params params;
    StatusCode status = lex_collect(tokens, &params);
    if (status != ST_OK) return status;
    status = check_keys(&params, required, 1, required, 1);
    if (status != ST_OK) return status;
    const char *id = lex_param(&params, "id");
    if (!lex_valid_name(id)) return ST_BAD_ARG;
    status = reg_remove(&engine->registry, id);
    if (status != ST_OK) return status;
    status = jrn_record(&engine->journal, &engine->registry, "REMOVE");
    if (status != ST_OK) return status;
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "OK REMOVE id=%s", id);
    out_push(output, line);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Tokens *tokens, Output *output) {
    static const char *required[] = {"steps"};
    Params params;
    StatusCode status = lex_collect(tokens, &params);
    if (status != ST_OK) return status;
    status = check_keys(&params, required, 1, required, 1);
    if (status != ST_OK) return status;
    i64 steps = 0;
    status = lex_parse_int(lex_param(&params, "steps"), 1, 100000, &steps);
    if (status != ST_OK) return status;
    i64 remaining = 0;
    status = jrn_rollback(&engine->journal, &engine->registry, steps, &remaining);
    if (status != ST_OK) return status;
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "OK ROLLBACK undone=%" PRId64 " remaining=%" PRId64, steps, remaining);
    out_push(output, line);
    return ST_OK;
}
