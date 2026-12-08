#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "lang", "segments", "chars", NULL};
static const char *UPDATE_KEYS[] = {"id", "progress", "quality", NULL};
static const char *ID_KEY[] = {"id"};
static const char *ROLLBACK_KEYS[] = {"id", "steps", NULL};

static StatusCode fail(Result *result, const char *code) {
    res_fail(result, code);
    if (strcmp(code, "ARG") == 0) {
        return ST_BAD_ARG;
    }
    if (strcmp(code, "EXISTS") == 0) {
        return ST_EXISTS;
    }
    if (strcmp(code, "NOTFOUND") == 0) {
        return ST_NOT_FOUND;
    }
    if (strcmp(code, "STATE") == 0) {
        return ST_STATE;
    }
    if (strcmp(code, "HISTORY") == 0) {
        return ST_HISTORY;
    }
    return ST_SYNTAX;
}

static int key_count(const char *const *keys) {
    int count = 0;
    while (keys[count] != NULL) {
        count++;
    }
    return count;
}

StatusCode ops_register(Registry *registry, Journal *journal, const Parsed *parsed, Result *result) {
    if (lex_reject_extra(parsed, REGISTER_KEYS, key_count(REGISTER_KEYS)) ||
        !lex_require_keys(parsed, REGISTER_KEYS, key_count(REGISTER_KEYS))) {
        return fail(result, "ARG");
    }
    char id[MAX_ID + 1];
    char lang[3];
    int64_t segments = 0;
    int64_t chars = 0;
    if (!lex_parse_id(parsed_get(parsed, "id"), id) ||
        !lex_parse_lang(parsed_get(parsed, "lang"), lang) ||
        !lex_parse_uint(parsed_get(parsed, "segments"), 100000, &segments) ||
        !lex_parse_uint(parsed_get(parsed, "chars"), 10000000, &chars) ||
        segments < 1) {
        return fail(result, "ARG");
    }
    if (reg_has(registry, id)) {
        return fail(result, "EXISTS");
    }
    Job job = dom_make_job(id, lang, segments, chars);
    if (!reg_add(registry, &job)) {
        return fail(result, "STATE");
    }
    Snapshot empty;
    memset(&empty, 0, sizeof(empty));
    jrn_record(journal, id, &empty, "REGISTER");
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK REGISTER id=%s lang=%s status=PENDING total=%" PRId64,
             id, lang, segments);
    res_add(result, line);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const Parsed *parsed, Result *result) {
    if (lex_reject_extra(parsed, UPDATE_KEYS, key_count(UPDATE_KEYS)) ||
        !lex_require_keys(parsed, ID_KEY, 1)) {
        return fail(result, "ARG");
    }
    char id[MAX_ID + 1];
    if (!lex_parse_id(parsed_get(parsed, "id"), id)) {
        return fail(result, "ARG");
    }
    if (parsed_get(parsed, "progress") == NULL && parsed_get(parsed, "quality") == NULL) {
        return fail(result, "ARG");
    }
    Job *job = reg_get(registry, id);
    if (job == NULL) {
        return fail(result, "NOTFOUND");
    }
    if (strcmp(job->status, "FINALIZED") == 0) {
        return fail(result, "STATE");
    }
    int64_t progress = job->translated;
    int64_t quality = job->quality;
    if (parsed_get(parsed, "progress") != NULL &&
        (!lex_parse_uint(parsed_get(parsed, "progress"), job->total, &progress) ||
         progress > job->total)) {
        return fail(result, "ARG");
    }
    if (parsed_get(parsed, "quality") != NULL &&
        !lex_parse_uint(parsed_get(parsed, "quality"), 10000, &quality)) {
        return fail(result, "ARG");
    }
    Snapshot before = dom_snapshot(job);
    jrn_record(journal, id, &before, "UPDATE");
    job->translated = progress;
    job->quality = quality;
    job->attempts++;
    snprintf(job->status, sizeof(job->status), "%s",
             dom_derive_status(progress, quality, job->total));
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line),
             "OK UPDATE id=%s status=%s progress=%" PRId64 " quality=%" PRId64 " attempts=%" PRId64,
             job->id, job->status, progress, quality, job->attempts);
    res_add(result, line);
    return ST_OK;
}

StatusCode ops_finalize(Registry *registry, Journal *journal, const Parsed *parsed, Result *result) {
    if (lex_reject_extra(parsed, ID_KEY, 1) || !lex_require_keys(parsed, ID_KEY, 1)) {
        return fail(result, "ARG");
    }
    char id[MAX_ID + 1];
    if (!lex_parse_id(parsed_get(parsed, "id"), id)) {
        return fail(result, "ARG");
    }
    Job *job = reg_get(registry, id);
    if (job == NULL) {
        return fail(result, "NOTFOUND");
    }
    if (strcmp(job->status, "READY") != 0) {
        return fail(result, "STATE");
    }
    Snapshot before = dom_snapshot(job);
    jrn_record(journal, id, &before, "FINALIZE");
    job->final_score = dom_projected_score(job);
    snprintf(job->status, sizeof(job->status), "FINALIZED");
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK FINALIZE id=%s status=FINALIZED score=%" PRId64,
             job->id, job->final_score);
    res_add(result, line);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const Parsed *parsed, Result *result) {
    if (lex_reject_extra(parsed, ID_KEY, 1) || !lex_require_keys(parsed, ID_KEY, 1)) {
        return fail(result, "ARG");
    }
    char id[MAX_ID + 1];
    if (!lex_parse_id(parsed_get(parsed, "id"), id)) {
        return fail(result, "ARG");
    }
    Job *job = reg_get(registry, id);
    if (job == NULL) {
        return fail(result, "NOTFOUND");
    }
    Snapshot before = dom_snapshot(job);
    jrn_record(journal, id, &before, "REMOVE");
    reg_remove(registry, id);
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK REMOVE id=%s status=REMOVED", id);
    res_add(result, line);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const Parsed *parsed, Result *result) {
    if (lex_reject_extra(parsed, ROLLBACK_KEYS, key_count(ROLLBACK_KEYS)) ||
        !lex_require_keys(parsed, ROLLBACK_KEYS, key_count(ROLLBACK_KEYS))) {
        return fail(result, "ARG");
    }
    char id[MAX_ID + 1];
    int64_t steps = 0;
    if (!lex_parse_id(parsed_get(parsed, "id"), id) ||
        !lex_parse_uint(parsed_get(parsed, "steps"), 10, &steps) || steps < 1) {
        return fail(result, "ARG");
    }
    Snapshot before;
    if (!jrn_take(journal, id, steps, &before)) {
        return fail(result, "HISTORY");
    }
    reg_restore(registry, id, &before);
    Job *job = reg_get(registry, id);
    const char *status = job == NULL ? "REMOVED" : job->status;
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK ROLLBACK id=%s steps=%" PRId64 " status=%s",
             id, steps, status);
    res_add(result, line);
    return ST_OK;
}
