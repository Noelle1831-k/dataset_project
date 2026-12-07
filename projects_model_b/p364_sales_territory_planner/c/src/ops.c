#include "common.h"

static StatusCode status_line(const Registry *registry, const char *verb,
                              const char *id, char *out, size_t cap) {
    int index = reg_find(registry, id);
    if (index < 0) return ST_NOT_FOUND;
    int64_t score = dom_score(&registry->items[index]);
    snprintf(out, cap, "OK %s ID=%s SCORE=%" PRId64 " COVERAGE=%s",
             verb, id, score, dom_coverage(score));
    return ST_OK;
}

StatusCode ops_register(Engine *engine, const PairList *pairs, char *out, size_t cap) {
    const char *required[] = {"id", "region", "segment", "product", "quota", "rep"};
    for (int index = 0; index < 6; index++) {
        if (!lex_pair_has(pairs, required[index])) return ST_BAD_ARG;
    }
    char id[NAME_LEN];
    char region[NAME_LEN];
    char segment[NAME_LEN];
    char product[NAME_LEN];
    char rep[REP_LEN];
    StatusCode status = lex_normalize_code(lex_pair_get(pairs, "id"), id, sizeof(id));
    if (status != ST_OK) return status;
    status = lex_normalize_code(lex_pair_get(pairs, "region"), region, sizeof(region));
    if (status != ST_OK) return status;
    status = lex_normalize_code(lex_pair_get(pairs, "segment"), segment, sizeof(segment));
    if (status != ST_OK) return status;
    status = lex_normalize_code(lex_pair_get(pairs, "product"), product, sizeof(product));
    if (status != ST_OK) return status;
    status = lex_normalize_rep(lex_pair_get(pairs, "rep"), rep, sizeof(rep));
    if (status != ST_OK) return status;
    int64_t quota;
    int64_t revenue = 0;
    int64_t customers = 0;
    int64_t share = 0;
    status = lex_parse_int(lex_pair_get(pairs, "quota"), &quota, 0, VALUE_MAX);
    if (status != ST_OK) return status;
    const char *optional = lex_pair_get(pairs, "revenue");
    if (optional != NULL) {
        status = lex_parse_int(optional, &revenue, 0, VALUE_MAX);
        if (status != ST_OK) return status;
    }
    optional = lex_pair_get(pairs, "customers");
    if (optional != NULL) {
        status = lex_parse_int(optional, &customers, 0, VALUE_MAX);
        if (status != ST_OK) return status;
    }
    optional = lex_pair_get(pairs, "share");
    if (optional != NULL) {
        status = lex_parse_int(optional, &share, 0, 10000);
        if (status != ST_OK) return status;
    }
    if (reg_find(&engine->reg, id) >= 0) return ST_DUP;
    Territory entity;
    status = dom_make(&entity, id, region, segment, product, quota, rep,
                      revenue, customers, share);
    if (status != ST_OK) return status;
    jrn_record(&engine->journal, &engine->reg, "REGISTER", id);
    status = reg_add(&engine->reg, &entity);
    if (status != ST_OK) return status;
    return status_line(&engine->reg, "REGISTER", id, out, cap);
}

StatusCode ops_update(Engine *engine, const PairList *pairs, char *out, size_t cap) {
    const char *raw_id = lex_pair_get(pairs, "id");
    if (raw_id == NULL || pairs->count < 2) return ST_BAD_ARG;
    char id[NAME_LEN];
    StatusCode status = lex_normalize_code(raw_id, id, sizeof(id));
    if (status != ST_OK) return status;
    int index = reg_find(&engine->reg, id);
    if (index < 0) return ST_NOT_FOUND;
    Territory next = engine->reg.items[index];
    for (int p = 0; p < pairs->count; p++) {
        const Pair *pair = &pairs->items[p];
        if (strcmp(pair->key, "id") == 0) continue;
        if (strcmp(pair->key, "rep") == 0) {
            char rep[REP_LEN];
            status = lex_normalize_rep(pair->value, rep, sizeof(rep));
            if (status != ST_OK) return status;
            dom_set_rep(&next, rep);
        } else {
            int64_t high = strcmp(pair->key, "share") == 0 ? 10000 : VALUE_MAX;
            int64_t value;
            status = lex_parse_int(pair->value, &value, 0, high);
            if (status != ST_OK) return status;
            status = dom_set_field(&next, pair->key, value);
            if (status != ST_OK) return status;
        }
    }
    jrn_record(&engine->journal, &engine->reg, "UPDATE", id);
    status = reg_replace(&engine->reg, &next);
    if (status != ST_OK) return status;
    return status_line(&engine->reg, "UPDATE", id, out, cap);
}

StatusCode ops_remove(Engine *engine, const PairList *pairs, char *out, size_t cap) {
    if (pairs->count != 1 || !lex_pair_has(pairs, "id")) return ST_BAD_ARG;
    char id[NAME_LEN];
    StatusCode status = lex_normalize_code(lex_pair_get(pairs, "id"), id, sizeof(id));
    if (status != ST_OK) return status;
    if (reg_find(&engine->reg, id) < 0) return ST_NOT_FOUND;
    jrn_record(&engine->journal, &engine->reg, "REMOVE", id);
    status = reg_remove(&engine->reg, id);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK REMOVE ID=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const PairList *pairs, char *out, size_t cap) {
    int64_t steps = 1;
    const char *raw = lex_pair_get(pairs, "n");
    if (raw != NULL) {
        StatusCode status = lex_parse_int(raw, &steps, 1, 1000);
        if (status != ST_OK) return status;
    }
    if (!jrn_undo(&engine->journal, &engine->reg, steps)) return ST_EMPTY;
    snprintf(out, cap, "OK ROLLBACK N=%" PRId64, steps);
    return ST_OK;
}

StatusCode ops_leaderboard(Engine *engine, const PairList *pairs, char *out, size_t cap) {
    int64_t limit = 5;
    const char *raw = lex_pair_get(pairs, "k");
    if (raw != NULL) {
        StatusCode status = lex_parse_int(raw, &limit, 1, 100);
        if (status != ST_OK) return status;
    }
    LeaderFilter filter;
    memset(&filter, 0, sizeof(filter));
    raw = lex_pair_get(pairs, "region");
    if (raw != NULL) {
        filter.has_region = 1;
        StatusCode status = lex_normalize_code(raw, filter.region, sizeof(filter.region));
        if (status != ST_OK) return status;
    }
    raw = lex_pair_get(pairs, "segment");
    if (raw != NULL) {
        filter.has_segment = 1;
        StatusCode status = lex_normalize_code(raw, filter.segment, sizeof(filter.segment));
        if (status != ST_OK) return status;
    }
    raw = lex_pair_get(pairs, "product");
    if (raw != NULL) {
        filter.has_product = 1;
        StatusCode status = lex_normalize_code(raw, filter.product, sizeof(filter.product));
        if (status != ST_OK) return status;
    }
    raw = lex_pair_get(pairs, "min_score");
    if (raw != NULL) {
        filter.has_min_score = 1;
        StatusCode status = lex_parse_int(raw, &filter.min_score, 0, 10000);
        if (status != ST_OK) return status;
    }
    return srch_leaderboard(&engine->reg, &filter, limit, out, cap);
}

StatusCode ops_report(Engine *engine, char *out, size_t cap) {
    Report report;
    StatusCode status = met_build(&engine->reg, jrn_depth(&engine->journal), &report);
    if (status != ST_OK) return status;
    met_format(&report, out, cap);
    return ST_OK;
}
