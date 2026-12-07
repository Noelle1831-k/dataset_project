#include "common.h"

static const char *const KEYS_CREATE[] = {"id", "owner", "lines", "priority"};
static const char *const KEYS_REVIEW[] = {"id", "lines"};
static const char *const KEYS_CONFLICT[] = {"id", "delta"};
static const char *const KEYS_ONE[] = {"id"};
static const char *const KEYS_FILTER[] = {"min_score", "status", "top"};
static const char *const KEYS_ROLLBACK[] = {"steps"};

void out_reset(OutLines *out)
{
    out->count = 0;
}

bool out_push(OutLines *out, const char *text)
{
    if (out->count >= OUT_MAX_LINES) {
        return false;
    }
    snprintf(out->text[out->count], OUT_LINE_MAX, "%s", text);
    out->count++;
    return true;
}

static StatusCode require_keys(const PairList *pairs, const char *const *keys, int count)
{
    for (int index = 0; index < count; index++) {
        if (!lex_has(pairs, keys[index])) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

static StatusCode handle_create(Engine *engine, const PairList *pairs, OutLines *out)
{
    StatusCode status = require_keys(pairs, KEYS_CREATE, 4);
    if (status != ST_OK) {
        return status;
    }
    char id[DOM_ID_MAX + 1];
    char owner[DOM_OWNER_MAX + 1];
    status = lex_ident(lex_value(pairs, "id"), DOM_ID_MAX, id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_ident(lex_value(pairs, "owner"), DOM_OWNER_MAX, owner);
    if (status != ST_OK) {
        return status;
    }
    int64_t lines = 0;
    int64_t priority = 0;
    status = lex_int(lex_value(pairs, "lines"), DOM_MIN_LINES, DOM_MAX_LINES, &lines);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(lex_value(pairs, "priority"), DOM_MIN_PRIORITY, DOM_MAX_PRIORITY, &priority);
    if (status != ST_OK) {
        return status;
    }
    Workspace workspace;
    status = ops_create(engine, id, owner, lines, priority, &workspace);
    if (status != ST_OK) {
        return status;
    }
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "OK CREATE id=%s rev=%" PRId64 " status=%s score=%" PRId64,
             workspace.id, workspace.rev, workspace.status, met_score(&workspace));
    return out_push(out, buffer) ? ST_OK : ST_RANGE;
}

static StatusCode handle_review(Engine *engine, const PairList *pairs, OutLines *out)
{
    StatusCode status = require_keys(pairs, KEYS_REVIEW, 2);
    if (status != ST_OK) {
        return status;
    }
    char id[DOM_ID_MAX + 1];
    status = lex_ident(lex_value(pairs, "id"), DOM_ID_MAX, id);
    if (status != ST_OK) {
        return status;
    }
    int64_t amount = 0;
    status = lex_int(lex_value(pairs, "lines"), 1, DOM_MAX_LINES, &amount);
    if (status != ST_OK) {
        return status;
    }
    Workspace workspace;
    status = ops_review(engine, id, amount, &workspace);
    if (status != ST_OK) {
        return status;
    }
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer),
             "OK REVIEW id=%s reviewed=%" PRId64 " coverage_bp=%" PRId64 " score=%" PRId64,
             workspace.id, workspace.reviewed, dom_coverage_bp(&workspace),
             met_score(&workspace));
    return out_push(out, buffer) ? ST_OK : ST_RANGE;
}

static StatusCode handle_conflict(Engine *engine, const PairList *pairs, OutLines *out)
{
    StatusCode status = require_keys(pairs, KEYS_CONFLICT, 2);
    if (status != ST_OK) {
        return status;
    }
    char id[DOM_ID_MAX + 1];
    status = lex_ident(lex_value(pairs, "id"), DOM_ID_MAX, id);
    if (status != ST_OK) {
        return status;
    }
    int64_t delta = 0;
    status = lex_int(lex_value(pairs, "delta"), -10, 10, &delta);
    if (status != ST_OK) {
        return status;
    }
    if (delta == 0) {
        return ST_BAD_ARG;
    }
    Workspace workspace;
    status = ops_conflict(engine, id, delta, &workspace);
    if (status != ST_OK) {
        return status;
    }
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "OK CONFLICT id=%s conflicts=%" PRId64 " score=%" PRId64,
             workspace.id, workspace.conflicts, met_score(&workspace));
    return out_push(out, buffer) ? ST_OK : ST_RANGE;
}

static StatusCode handle_merge(Engine *engine, const PairList *pairs, OutLines *out)
{
    StatusCode status = require_keys(pairs, KEYS_ONE, 1);
    if (status != ST_OK) {
        return status;
    }
    char id[DOM_ID_MAX + 1];
    status = lex_ident(lex_value(pairs, "id"), DOM_ID_MAX, id);
    if (status != ST_OK) {
        return status;
    }
    Workspace workspace;
    status = ops_merge(engine, id, &workspace);
    if (status != ST_OK) {
        return status;
    }
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "OK MERGE id=%s rev=%" PRId64 " status=%s score=%" PRId64,
             workspace.id, workspace.rev, workspace.status, met_score(&workspace));
    return out_push(out, buffer) ? ST_OK : ST_RANGE;
}

static StatusCode handle_report(Engine *engine, const PairList *pairs, OutLines *out)
{
    StatusCode status = require_keys(pairs, KEYS_ONE, 1);
    if (status != ST_OK) {
        return status;
    }
    char id[DOM_ID_MAX + 1];
    status = lex_ident(lex_value(pairs, "id"), DOM_ID_MAX, id);
    if (status != ST_OK) {
        return status;
    }
    StatusCode lookup_status = ST_OK;
    const Workspace *workspace = ops_lookup(engine, id, &lookup_status);
    if (workspace == NULL) {
        return lookup_status;
    }
    char buffer[OUT_LINE_MAX];
    met_detail(workspace, buffer, sizeof(buffer));
    return out_push(out, buffer) ? ST_OK : ST_RANGE;
}

static StatusCode handle_filter(Engine *engine, const PairList *pairs, OutLines *out)
{
    StatusCode status = require_keys(pairs, KEYS_FILTER, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t min_score = 0;
    status = lex_int(lex_value(pairs, "min_score"), 0, 100, &min_score);
    if (status != ST_OK) {
        return status;
    }
    char status_filter[DOM_STATUS_MAX + 1];
    status_filter[0] = '\0';
    if (lex_has(pairs, "status")) {
        status = srch_status_filter(lex_value(pairs, "status"), status_filter, sizeof(status_filter));
        if (status != ST_OK) {
            return status;
        }
    }
    int64_t limit = -1;
    if (lex_has(pairs, "top")) {
        status = lex_int(lex_value(pairs, "top"), 1, MAX_TOP_VALUE, &limit);
        if (status != ST_OK) {
            return status;
        }
    }
    return srch_filter(&engine->reg, min_score, status_filter, limit, out);
}

static StatusCode handle_rollback(Engine *engine, const PairList *pairs, OutLines *out)
{
    StatusCode status = require_keys(pairs, KEYS_ROLLBACK, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    status = lex_int(lex_value(pairs, "steps"), 1, MAX_STEPS_VALUE, &steps);
    if (status != ST_OK) {
        return status;
    }
    int64_t restored = 0;
    status = ops_rollback(engine, steps, &restored);
    if (status != ST_OK) {
        return status;
    }
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "OK ROLLBACK steps=%" PRId64 " remaining=%d",
             restored, jrn_size(&engine->jrn));
    return out_push(out, buffer) ? ST_OK : ST_RANGE;
}

static StatusCode dispatch(Engine *engine, const char *command, const TokenList *tokens,
                           OutLines *out)
{
    PairList pairs;
    StatusCode status = ST_OK;
    if (strcmp(command, "CREATE") == 0) {
        status = lex_pairs(tokens, KEYS_CREATE, 4, &pairs);
        return status != ST_OK ? status : handle_create(engine, &pairs, out);
    }
    if (strcmp(command, "REVIEW") == 0) {
        status = lex_pairs(tokens, KEYS_REVIEW, 2, &pairs);
        return status != ST_OK ? status : handle_review(engine, &pairs, out);
    }
    if (strcmp(command, "CONFLICT") == 0) {
        status = lex_pairs(tokens, KEYS_CONFLICT, 2, &pairs);
        return status != ST_OK ? status : handle_conflict(engine, &pairs, out);
    }
    if (strcmp(command, "MERGE") == 0) {
        status = lex_pairs(tokens, KEYS_ONE, 1, &pairs);
        return status != ST_OK ? status : handle_merge(engine, &pairs, out);
    }
    if (strcmp(command, "REPORT") == 0) {
        status = lex_pairs(tokens, KEYS_ONE, 1, &pairs);
        return status != ST_OK ? status : handle_report(engine, &pairs, out);
    }
    if (strcmp(command, "FILTER") == 0) {
        status = lex_pairs(tokens, KEYS_FILTER, 3, &pairs);
        return status != ST_OK ? status : handle_filter(engine, &pairs, out);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        status = lex_pairs(tokens, KEYS_ROLLBACK, 1, &pairs);
        return status != ST_OK ? status : handle_rollback(engine, &pairs, out);
    }
    return ST_UNKNOWN;
}

int main(void)
{
    static Engine engine;
    static OutLines out;
    char line[1024];
    reg_init(&engine.reg);
    jrn_init(&engine.jrn);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        StatusCode status = lex_tokenize(line, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        char command[LEX_TOKEN_MAX];
        status = lex_command(&tokens, command, sizeof(command));
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            printf("BYE\n");
            return 0;
        }
        out_reset(&out);
        status = dispatch(&engine, command, &tokens, &out);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        for (int index = 0; index < out.count; index++) {
            printf("%s\n", out.text[index]);
        }
    }
    return 0;
}
