#include "common.h"

static const char *const REG_KEYS[5] = {"id", "lang", "tags", "score", "size"};
static const char *const UPD_KEYS[3] = {"id", "score", "tags"};
static const char *const ID_KEYS[1] = {"id"};
static const char *const N_KEYS[1] = {"n"};
static const char *const K_KEYS[1] = {"k"};
static const char *const FILTER_KEYS[7] = {"lang", "tag", "min", "max", "sort", "order", "limit"};

static StatusCode do_register(Engine *eng, const LexFields *fields, OutBuf *out)
{
    Snippet snip;
    Snippet probe;
    int64_t score = 0;
    int64_t size = 0;
    const char *sid;
    const char *lang;
    if (!lex_keys(fields, REG_KEYS, 5, REG_KEYS, 5)) {
        return ST_SYNTAX;
    }
    sid = lex_get(fields, "id");
    if (!dom_is_id(sid)) {
        return ST_BAD_ARG;
    }
    lang = lex_get(fields, "lang");
    if (!dom_is_lang(lang)) {
        return ST_BAD_ARG;
    }
    memset(&snip, 0, sizeof snip);
    if (!dom_parse_tags(lex_get(fields, "tags"), &snip)) {
        return ST_BAD_ARG;
    }
    if (!lex_int(lex_get(fields, "score"), SCORE_FLOOR, SCORE_CEIL, &score)) {
        return ST_BAD_ARG;
    }
    if (!lex_int(lex_get(fields, "size"), SIZE_FLOOR, SIZE_CEIL, &size)) {
        return ST_BAD_ARG;
    }
    if (reg_fetch(&eng->reg, sid, &probe)) {
        return ST_EXISTS;
    }
    snprintf(snip.id, sizeof snip.id, "%s", sid);
    snprintf(snip.lang, sizeof snip.lang, "%s", lang);
    snip.score = score;
    snip.size = size;
    snip.version = 1;
    snip.used = 1;
    reg_put(&eng->reg, &snip);
    jrn_record(&eng->journal, "reg", sid, 0, NULL);
    met_emit(out, "OK REGISTER id=%s v=1 total=%d", sid, reg_count(&eng->reg));
    return ST_OK;
}

static StatusCode do_update(Engine *eng, const LexFields *fields, OutBuf *out)
{
    Snippet current;
    Snippet next;
    char joined[OUT_LINE_MAX];
    const char *sid;
    const char *score_text;
    const char *tags_text;
    if (!lex_keys(fields, UPD_KEYS, 3, ID_KEYS, 1)) {
        return ST_SYNTAX;
    }
    score_text = lex_get(fields, "score");
    tags_text = lex_get(fields, "tags");
    if (score_text == NULL && tags_text == NULL) {
        return ST_SYNTAX;
    }
    sid = lex_get(fields, "id");
    if (!dom_is_id(sid)) {
        return ST_BAD_ARG;
    }
    if (!reg_fetch(&eng->reg, sid, &current)) {
        return ST_NOT_FOUND;
    }
    next = current;
    if (score_text != NULL) {
        int64_t score = 0;
        if (!lex_int(score_text, SCORE_FLOOR, SCORE_CEIL, &score)) {
            return ST_BAD_ARG;
        }
        next.score = score;
    }
    if (tags_text != NULL) {
        if (!dom_parse_tags(tags_text, &next)) {
            return ST_BAD_ARG;
        }
    }
    next.version = current.version + 1;
    next.used = 1;
    jrn_record(&eng->journal, "upd", sid, 1, &current);
    reg_put(&eng->reg, &next);
    dom_join_tags(&next, joined, sizeof joined);
    met_emit(out, "OK UPDATE id=%s v=%" PRId64 " score=%" PRId64 " tags=%s", sid, next.version,
             next.score, joined);
    return ST_OK;
}

static StatusCode do_remove(Engine *eng, const LexFields *fields, OutBuf *out)
{
    Snippet current;
    const char *sid;
    if (!lex_keys(fields, ID_KEYS, 1, ID_KEYS, 1)) {
        return ST_SYNTAX;
    }
    sid = lex_get(fields, "id");
    if (!dom_is_id(sid)) {
        return ST_BAD_ARG;
    }
    if (!reg_fetch(&eng->reg, sid, &current)) {
        return ST_NOT_FOUND;
    }
    jrn_record(&eng->journal, "rm", sid, 1, &current);
    reg_remove(&eng->reg, sid);
    met_emit(out, "OK REMOVE id=%s total=%d", sid, reg_count(&eng->reg));
    return ST_OK;
}

static StatusCode do_rollback(Engine *eng, const LexFields *fields, OutBuf *out)
{
    int64_t steps = 0;
    int64_t applied = 0;
    if (!lex_keys(fields, N_KEYS, 1, N_KEYS, 1)) {
        return ST_SYNTAX;
    }
    if (!lex_int(lex_get(fields, "n"), 1, ROLLBACK_MAX, &steps)) {
        return ST_BAD_ARG;
    }
    if (jrn_empty(&eng->journal)) {
        return ST_EMPTY;
    }
    if (steps > (int64_t)jrn_depth(&eng->journal)) {
        return ST_RANGE;
    }
    for (int64_t step = 0; step < steps; step++) {
        JournalEntry entry;
        if (!jrn_pop(&eng->journal, &entry)) {
            break;
        }
        if (strcmp(entry.kind, "reg") == 0) {
            reg_remove(&eng->reg, entry.id);
        } else {
            reg_put(&eng->reg, &entry.snapshot);
        }
        applied++;
    }
    met_emit(out, "OK ROLLBACK applied=%" PRId64 " total=%d", applied, reg_count(&eng->reg));
    return ST_OK;
}

static StatusCode do_filter(Engine *eng, const LexFields *fields, OutBuf *out)
{
    Query query;
    const char *sort_key;
    const char *order;
    const char *limit_text;
    const char *lang;
    const char *tag;
    char limit_buf[8];
    int64_t limit = 0;
    if (!lex_keys(fields, FILTER_KEYS, 7, NULL, 0)) {
        return ST_SYNTAX;
    }
    sort_key = lex_get(fields, "sort");
    if (sort_key == NULL) {
        sort_key = "score";
    }
    if (!dom_is_sort(sort_key)) {
        return ST_BAD_ARG;
    }
    order = lex_get(fields, "order");
    if (order == NULL) {
        order = "desc";
    }
    if (!dom_is_order(order)) {
        return ST_BAD_ARG;
    }
    limit_text = lex_get(fields, "limit");
    if (limit_text == NULL) {
        snprintf(limit_buf, sizeof limit_buf, "%d", LIMIT_DEFAULT);
        limit_text = limit_buf;
    }
    if (!lex_int(limit_text, 0, LIMIT_MAX, &limit)) {
        return ST_BAD_ARG;
    }
    memset(&query, 0, sizeof query);
    query.low = SCORE_FLOOR;
    query.high = SCORE_CEIL;
    query.limit = (int)limit;
    snprintf(query.sort_key, sizeof query.sort_key, "%s", sort_key);
    snprintf(query.order, sizeof query.order, "%s", order);
    lang = lex_get(fields, "lang");
    if (lang != NULL) {
        if (!dom_is_lang(lang)) {
            return ST_BAD_ARG;
        }
        query.has_lang = 1;
        snprintf(query.lang, sizeof query.lang, "%s", lang);
    }
    tag = lex_get(fields, "tag");
    if (tag != NULL) {
        if (!dom_is_tag(tag)) {
            return ST_BAD_ARG;
        }
        query.has_tag = 1;
        snprintf(query.tag, sizeof query.tag, "%s", tag);
    }
    if (lex_get(fields, "min") != NULL) {
        if (!lex_int(lex_get(fields, "min"), SCORE_FLOOR, SCORE_CEIL, &query.low)) {
            return ST_BAD_ARG;
        }
    }
    if (lex_get(fields, "max") != NULL) {
        if (!lex_int(lex_get(fields, "max"), SCORE_FLOOR, SCORE_CEIL, &query.high)) {
            return ST_BAD_ARG;
        }
    }
    if (query.low > query.high) {
        return ST_BAD_ARG;
    }
    srch_filter(&eng->reg, &query, out);
    return ST_OK;
}

static StatusCode do_leaderboard(Engine *eng, const LexFields *fields, OutBuf *out)
{
    int64_t top = 0;
    if (!lex_keys(fields, K_KEYS, 1, K_KEYS, 1)) {
        return ST_SYNTAX;
    }
    if (!lex_int(lex_get(fields, "k"), 1, 20, &top)) {
        return ST_BAD_ARG;
    }
    srch_leaderboard(&eng->reg, (int)top, out);
    return ST_OK;
}

static StatusCode do_report(Engine *eng, const LexFields *fields, OutBuf *out)
{
    if (!lex_keys(fields, NULL, 0, NULL, 0)) {
        return ST_SYNTAX;
    }
    met_report(&eng->reg, out);
    return ST_OK;
}

void ops_init(Engine *eng)
{
    reg_init(&eng->reg);
    jrn_init(&eng->journal);
}

StatusCode ops_dispatch(Engine *eng, const char *verb, const LexFields *fields, OutBuf *out)
{
    if (strcmp(verb, "REGISTER") == 0) {
        return do_register(eng, fields, out);
    }
    if (strcmp(verb, "UPDATE") == 0) {
        return do_update(eng, fields, out);
    }
    if (strcmp(verb, "REMOVE") == 0) {
        return do_remove(eng, fields, out);
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        return do_rollback(eng, fields, out);
    }
    if (strcmp(verb, "FILTER") == 0) {
        return do_filter(eng, fields, out);
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        return do_leaderboard(eng, fields, out);
    }
    if (strcmp(verb, "REPORT") == 0) {
        return do_report(eng, fields, out);
    }
    return ST_UNKNOWN;
}
