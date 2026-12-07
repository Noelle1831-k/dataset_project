#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "target", "mode", "size", "ratio"};
static const char *const UPDATE_KEYS[] = {"id", "target", "mode", "size", "ratio"};
static const char *const REMOVE_KEYS[] = {"id"};
static const char *const RESTORE_KEYS[] = {"id", "budget"};
static const char *const ROLLBACK_KEYS[] = {"steps"};

StatusCode ops_register(Registry *registry, Journal *journal, const ArgList *args,
                        char out[], size_t cap, char err[LEX_ERR_MAX]) {
    if (lex_check_keys(args, REGISTER_KEYS, 5, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *ident = lex_require(args, "id", err);
    const char *target = lex_require(args, "target", err);
    const char *mode = lex_require(args, "mode", err);
    const char *size_text = lex_require(args, "size", err);
    if (ident == NULL || target == NULL || mode == NULL || size_text == NULL) {
        return ST_BAD_ARG;
    }
    int64_t size = 0;
    if (lex_decode_bounded(size_text, 0, DOM_SIZE_MAX, &size, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    int has_ratio = lex_has(args, "ratio");
    int64_t ratio = 0;
    if (has_ratio && lex_decode_bounded(lex_value(args, "ratio"), 0,
                                        DOM_RATIO_MAX, &ratio, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    Archive archive;
    if (dom_build(ident, target, mode, size, has_ratio, ratio, &archive, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_find(registry, archive.ident) != NULL) {
        snprintf(err, LEX_ERR_MAX, "DUP_ID");
        return ST_BAD_ARG;
    }
    Snapshot snapshot;
    reg_snapshot(registry, &snapshot);
    jrn_push(journal, "REGISTER", &snapshot);
    reg_add(registry, &archive);
    snprintf(out, cap, "OK REGISTER %s %" PRId64 " %" PRId64,
             archive.ident, archive.size, archive.ratio);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const ArgList *args,
                      char out[], size_t cap, char err[LEX_ERR_MAX]) {
    if (lex_check_keys(args, UPDATE_KEYS, 5, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *ident = lex_require(args, "id", err);
    if (ident == NULL) {
        return ST_BAD_ARG;
    }
    int has_field = lex_has(args, "target") || lex_has(args, "mode") ||
                    lex_has(args, "size") || lex_has(args, "ratio");
    if (!has_field) {
        snprintf(err, LEX_ERR_MAX, "NO_FIELDS");
        return ST_BAD_ARG;
    }
    Archive *found = reg_find(registry, ident);
    if (found == NULL) {
        snprintf(err, LEX_ERR_MAX, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    Archive current = *found;
    const char *target = lex_has(args, "target") ? lex_value(args, "target")
                                                  : current.target;
    const char *mode = lex_has(args, "mode") ? lex_value(args, "mode") : current.mode;
    int64_t size = current.size;
    if (lex_has(args, "size") &&
        lex_decode_bounded(lex_value(args, "size"), 0, DOM_SIZE_MAX, &size, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    char normalized[5];
    if (dom_normalize_mode(mode, normalized, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    int64_t ratio = current.ratio;
    if (lex_has(args, "ratio")) {
        if (lex_decode_bounded(lex_value(args, "ratio"), 0, DOM_RATIO_MAX,
                               &ratio, err) != ST_OK) {
            return ST_BAD_ARG;
        }
    } else if (lex_has(args, "mode") && strcmp(normalized, current.mode) != 0) {
        ratio = dom_default_ratio(normalized);
    }
    Archive updated;
    if (dom_build(ident, target, normalized, size, 1, ratio, &updated, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    Snapshot snapshot;
    reg_snapshot(registry, &snapshot);
    jrn_push(journal, "UPDATE", &snapshot);
    reg_add(registry, &updated);
    snprintf(out, cap, "OK UPDATE %s %" PRId64 " %" PRId64,
             ident, updated.size, updated.ratio);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const ArgList *args,
                      char out[], size_t cap, char err[LEX_ERR_MAX]) {
    if (lex_check_keys(args, REMOVE_KEYS, 1, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *ident = lex_require(args, "id", err);
    if (ident == NULL) {
        return ST_BAD_ARG;
    }
    Archive *found = reg_find(registry, ident);
    if (found == NULL) {
        snprintf(err, LEX_ERR_MAX, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    Archive saved = *found;
    Snapshot snapshot;
    reg_snapshot(registry, &snapshot);
    jrn_push(journal, "REMOVE", &snapshot);
    reg_remove(registry, ident);
    snprintf(out, cap, "OK REMOVE %s %" PRId64, ident, saved.size);
    return ST_OK;
}

StatusCode ops_restore(Registry *registry, const ArgList *args,
                       char out[], size_t cap, char err[LEX_ERR_MAX]) {
    if (lex_check_keys(args, RESTORE_KEYS, 2, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *ident = lex_require(args, "id", err);
    if (ident == NULL) {
        return ST_BAD_ARG;
    }
    Archive *found = reg_find(registry, ident);
    if (found == NULL) {
        snprintf(err, LEX_ERR_MAX, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    int has_budget = lex_has(args, "budget");
    int64_t budget = 0;
    if (has_budget && lex_decode_bounded(lex_value(args, "budget"), 0,
                                         OPS_BUDGET_MAX, &budget, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    int64_t cost = dom_restore_cost(found);
    int64_t remaining = 0;
    const char *status = dom_restore_status(cost, has_budget, budget, &remaining);
    snprintf(out, cap, "OK RESTORE %s %s %" PRId64 " %" PRId64,
             ident, status, cost, remaining);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const ArgList *args,
                        char out[], size_t cap, char err[LEX_ERR_MAX]) {
    if (lex_check_keys(args, ROLLBACK_KEYS, 1, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *steps_text = lex_require(args, "steps", err);
    if (steps_text == NULL) {
        return ST_BAD_ARG;
    }
    int64_t steps = 0;
    if (lex_decode_bounded(steps_text, 1, 1000, &steps, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    int64_t depth = 0;
    if (jrn_rollback(journal, registry, steps, &depth, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    snprintf(out, cap, "OK ROLLBACK %" PRId64 " %" PRId64, steps, depth);
    return ST_OK;
}
