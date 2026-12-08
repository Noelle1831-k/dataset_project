#include "common.h"

void out_init(LineList *list) {
    list->items = NULL;
    list->len = 0;
    list->cap = 0;
}

void out_free(LineList *list) {
    size_t index;
    for (index = 0; index < list->len; ++index) {
        free(list->items[index]);
    }
    free(list->items);
    list->items = NULL;
    list->len = 0;
    list->cap = 0;
}

bool out_add(LineList *list, const char *text) {
    char *copy;
    if (list->len == list->cap) {
        size_t next = list->cap == 0 ? 8 : list->cap * 2;
        char **grown = (char **)realloc(list->items, next * sizeof(char *));
        if (grown == NULL) {
            return false;
        }
        list->items = grown;
        list->cap = next;
    }
    copy = (char *)malloc(strlen(text) + 1);
    if (copy == NULL) {
        return false;
    }
    strcpy(copy, text);
    list->items[list->len] = copy;
    list->len += 1;
    return true;
}

bool out_addf(LineList *list, const char *format, ...) {
    va_list args;
    va_list probe;
    int needed;
    char *buffer;
    bool ok;
    va_start(args, format);
    va_copy(probe, args);
    needed = vsnprintf(NULL, 0, format, probe);
    va_end(probe);
    if (needed < 0) {
        va_end(args);
        return false;
    }
    buffer = (char *)malloc((size_t)needed + 1);
    if (buffer == NULL) {
        va_end(args);
        return false;
    }
    vsnprintf(buffer, (size_t)needed + 1, format, args);
    va_end(args);
    ok = out_add(list, buffer);
    free(buffer);
    return ok;
}

static bool check_arity(const TokenList *tokens, size_t expected, ErrorCode *err) {
    if (tokens->count != expected) {
        return err_fail(err, "SYNTAX");
    }
    return true;
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(OperationEngine *engine) {
    jrn_free(&engine->journal);
    reg_free(&engine->registry);
}

static bool handle_register(OperationEngine *engine, const TokenList *tokens,
                            LineList *out, ErrorCode *err) {
    int64_t total;
    int64_t covered;
    int64_t threshold;
    CoverageUnit unit;
    if (!check_arity(tokens, 6, err)) {
        return false;
    }
    if (!lex_positive(tokens->items[3], &total, err) ||
        !lex_nonnegative(tokens->items[4], &covered, err) ||
        !lex_nonnegative(tokens->items[5], &threshold, err)) {
        return false;
    }
    if (!dom_build(tokens->items[1], tokens->items[2], total, covered, threshold,
                   &unit, err)) {
        return false;
    }
    if (reg_contains(&engine->registry, unit.id)) {
        return err_fail(err, "DUP_ID");
    }
    if (!jrn_record(&engine->journal, &engine->registry, err)) {
        return false;
    }
    if (!reg_add(&engine->registry, &unit, err)) {
        return false;
    }
    if (!out_addf(out, "OK REGISTERED %s %" PRId64, unit.id, unit.bps)) {
        return err_fail(err, "INTERNAL");
    }
    return true;
}

static bool handle_update(OperationEngine *engine, const TokenList *tokens,
                          LineList *out, ErrorCode *err) {
    const CoverageUnit *old;
    int64_t total;
    int64_t covered;
    int64_t threshold;
    CoverageUnit unit;
    if (tokens->count != 4 && tokens->count != 5) {
        return err_fail(err, "SYNTAX");
    }
    old = reg_find(&engine->registry, tokens->items[1]);
    if (old == NULL) {
        return err_fail(err, "NOT_FOUND");
    }
    if (!lex_positive(tokens->items[2], &total, err) ||
        !lex_nonnegative(tokens->items[3], &covered, err)) {
        return false;
    }
    if (tokens->count == 4) {
        threshold = old->threshold;
    } else if (!lex_nonnegative(tokens->items[4], &threshold, err)) {
        return false;
    }
    if (!dom_build(tokens->items[1], old->path, total, covered, threshold, &unit, err)) {
        return false;
    }
    if (!jrn_record(&engine->journal, &engine->registry, err)) {
        return false;
    }
    if (!reg_replace(&engine->registry, &unit, err)) {
        return false;
    }
    if (!out_addf(out, "OK UPDATED %s %" PRId64, unit.id, unit.bps)) {
        return err_fail(err, "INTERNAL");
    }
    return true;
}

static bool handle_remove(OperationEngine *engine, const TokenList *tokens,
                          LineList *out, ErrorCode *err) {
    const CoverageUnit *unit;
    char id[LEX_MAX_ID + 1];
    if (!check_arity(tokens, 2, err)) {
        return false;
    }
    if (!lex_is_ident(tokens->items[1])) {
        return err_fail(err, "BAD_ID");
    }
    unit = reg_find(&engine->registry, tokens->items[1]);
    if (unit == NULL) {
        return err_fail(err, "NOT_FOUND");
    }
    memcpy(id, unit->id, strlen(unit->id) + 1);
    if (!jrn_record(&engine->journal, &engine->registry, err)) {
        return false;
    }
    if (!reg_remove(&engine->registry, id, err)) {
        return false;
    }
    if (!out_addf(out, "OK REMOVED %s", id)) {
        return err_fail(err, "INTERNAL");
    }
    return true;
}

static bool handle_inspect(OperationEngine *engine, const TokenList *tokens,
                           LineList *out, ErrorCode *err) {
    const CoverageUnit *unit;
    char line[512];
    if (!check_arity(tokens, 2, err)) {
        return false;
    }
    unit = reg_find(&engine->registry, tokens->items[1]);
    if (unit == NULL) {
        return err_fail(err, "NOT_FOUND");
    }
    dom_line(unit, line, sizeof(line));
    if (!out_add(out, line)) {
        return err_fail(err, "INTERNAL");
    }
    return true;
}

static bool handle_filter(OperationEngine *engine, const TokenList *tokens,
                          LineList *out, ErrorCode *err) {
    FilterSpec spec;
    UnitVec listed;
    UnitVec filtered;
    Band parsed;
    size_t index;
    memset(&spec, 0, sizeof(spec));
    spec.low = 0;
    spec.high = 10000;
    for (index = 1; index < tokens->count; ++index) {
        char key[32];
        char value[LEX_MAX_TOKEN + 1];
        if (!lex_key_value(tokens->items[index], key, sizeof(key), value, sizeof(value), err)) {
            return false;
        }
        dom_lower(key);
        if (strcmp(key, "min") == 0) {
            if (!lex_nonnegative(value, &spec.low, err)) {
                return false;
            }
        } else if (strcmp(key, "max") == 0) {
            if (!lex_nonnegative(value, &spec.high, err)) {
                return false;
            }
        } else if (strcmp(key, "status") == 0) {
            dom_upper(value);
            if (strlen(value) >= sizeof(spec.band)) {
                return err_fail(err, "BAD_STATUS");
            }
            strcpy(spec.band, value);
            spec.has_band = true;
        } else {
            return err_fail(err, "SYNTAX");
        }
    }
    if (spec.has_band && !dom_parse_band(spec.band, &parsed)) {
        return err_fail(err, "BAD_STATUS");
    }
    if (spec.low > spec.high) {
        return err_fail(err, "RANGE");
    }
    if (!reg_list(&engine->registry, &listed, err)) {
        return false;
    }
    if (!srch_filter(&listed, &spec, &filtered, err)) {
        reg_vec_free(&listed);
        reg_vec_free(&filtered);
        return false;
    }
    reg_vec_free(&listed);
    if (filtered.len == 0) {
        reg_vec_free(&filtered);
        if (!out_add(out, "EMPTY")) {
            return err_fail(err, "INTERNAL");
        }
        return true;
    }
    for (index = 0; index < filtered.len; ++index) {
        char line[512];
        dom_line(&filtered.items[index], line, sizeof(line));
        if (!out_add(out, line)) {
            reg_vec_free(&filtered);
            return err_fail(err, "INTERNAL");
        }
    }
    reg_vec_free(&filtered);
    return true;
}

static bool handle_leaderboard(OperationEngine *engine, const TokenList *tokens,
                               LineList *out, ErrorCode *err) {
    UnitVec listed;
    UnitVec ranked;
    int64_t count;
    size_t index;
    if (tokens->count > 2) {
        return err_fail(err, "SYNTAX");
    }
    count = 5;
    if (tokens->count == 2 && !lex_positive(tokens->items[1], &count, err)) {
        return false;
    }
    if (!reg_list(&engine->registry, &listed, err)) {
        return false;
    }
    if (!srch_top_k(&listed, count, &ranked, err)) {
        reg_vec_free(&listed);
        reg_vec_free(&ranked);
        return false;
    }
    reg_vec_free(&listed);
    if (ranked.len == 0) {
        reg_vec_free(&ranked);
        if (!out_add(out, "EMPTY")) {
            return err_fail(err, "INTERNAL");
        }
        return true;
    }
    for (index = 0; index < ranked.len; ++index) {
        if (!out_addf(out, "RANK %zu %s %" PRId64, index + 1, ranked.items[index].id,
                      ranked.items[index].bps)) {
            reg_vec_free(&ranked);
            return err_fail(err, "INTERNAL");
        }
    }
    reg_vec_free(&ranked);
    return true;
}

static bool handle_report(OperationEngine *engine, const TokenList *tokens,
                          LineList *out, ErrorCode *err) {
    UnitVec listed;
    bool ok;
    if (!check_arity(tokens, 1, err)) {
        return false;
    }
    if (!reg_list(&engine->registry, &listed, err)) {
        return false;
    }
    ok = met_report(&listed, out, err);
    reg_vec_free(&listed);
    return ok;
}

static bool handle_rollback(OperationEngine *engine, const TokenList *tokens,
                            LineList *out, ErrorCode *err) {
    int64_t steps;
    size_t remaining;
    if (!check_arity(tokens, 2, err)) {
        return false;
    }
    if (!lex_nonnegative(tokens->items[1], &steps, err)) {
        return false;
    }
    if (steps < 1) {
        return err_fail(err, "RANGE");
    }
    if (jrn_depth(&engine->journal) == 0) {
        return err_fail(err, "NO_HISTORY");
    }
    if (!jrn_rollback(&engine->journal, &engine->registry, steps, &remaining, err)) {
        return false;
    }
    if (!out_addf(out, "OK ROLLBACK %" PRId64 " %zu", steps, remaining)) {
        return err_fail(err, "INTERNAL");
    }
    return true;
}

bool ops_execute(OperationEngine *engine, const TokenList *tokens, LineList *out,
                 bool *stop, ErrorCode *err) {
    char command[LEX_MAX_TOKEN + 1];
    *stop = false;
    if (tokens->count == 0) {
        return true;
    }
    memcpy(command, tokens->items[0], strlen(tokens->items[0]) + 1);
    dom_upper(command);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (!check_arity(tokens, 1, err)) {
            return false;
        }
        *stop = true;
        return true;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return handle_register(engine, tokens, out, err);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return handle_update(engine, tokens, out, err);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return handle_remove(engine, tokens, out, err);
    }
    if (strcmp(command, "INSPECT") == 0) {
        return handle_inspect(engine, tokens, out, err);
    }
    if (strcmp(command, "FILTER") == 0) {
        return handle_filter(engine, tokens, out, err);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return handle_leaderboard(engine, tokens, out, err);
    }
    if (strcmp(command, "REPORT") == 0) {
        return handle_report(engine, tokens, out, err);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return handle_rollback(engine, tokens, out, err);
    }
    return err_fail(err, "UNKNOWN_COMMAND");
}
