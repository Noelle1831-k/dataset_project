#include "common.h"

static const char *const OPS_UPDATE_KEYS[] = {"id", "cost", "slots", "status", "duration"};
static const char *const OPS_ROLLBACK_KEYS[] = {"n"};

static const char *ops_get(const FieldMap *values, const char *key) {
    for (int index = 0; index < values->count; index++) {
        if (strcmp(values->items[index].key, key) == 0) {
            return values->items[index].value;
        }
    }
    return NULL;
}

static bool ops_allowed(const char *const *keys, int n, const char *key) {
    for (int index = 0; index < n; index++) {
        if (strcmp(keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

static StatusCode ops_exact(Engine *eng, const FieldMap *values, const char *const *keys, int n) {
    for (int index = 0; index < values->count; index++) {
        if (!ops_allowed(keys, n, values->items[index].key)) {
            eng->err = "EXTRA_ARG";
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < n; index++) {
        if (ops_get(values, keys[index]) == NULL) {
            eng->err = "BAD_FIELD";
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

static StatusCode ops_known(Engine *eng, const FieldMap *values, const char *const *keys, int n) {
    for (int index = 0; index < values->count; index++) {
        if (!ops_allowed(keys, n, values->items[index].key)) {
            eng->err = "EXTRA_ARG";
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

static StatusCode ops_register(Engine *eng, const FieldMap *values, char *out, size_t cap) {
    Experience exp;
    const char *err = NULL;
    StatusCode status = dom_build_experience(values, &exp, &err);
    if (status != ST_OK) {
        eng->err = err;
        return status;
    }
    if (reg_has(&eng->reg, exp.ident)) {
        eng->err = "DUP_ID";
        return ST_BAD_ARG;
    }
    reg_add(&eng->reg, &exp);
    jrn_register(&eng->journal, exp.ident);
    snprintf(out, cap, "OK REGISTER id=%s\n", exp.ident);
    return ST_OK;
}

static StatusCode ops_update(Engine *eng, const FieldMap *values, char *out, size_t cap) {
    StatusCode status = ops_known(eng, values, OPS_UPDATE_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    if (ops_get(values, "id") == NULL) {
        eng->err = "BAD_FIELD";
        return ST_BAD_ARG;
    }
    char ident[ID_CAP];
    const char *err = NULL;
    status = lex_parse_word(ops_get(values, "id"), 1, 32, LEX_ID_ALPHABET, "BAD_ID",
                            ident, sizeof(ident), &err);
    if (status != ST_OK) {
        eng->err = err;
        return status;
    }
    Experience *exp = reg_find(&eng->reg, ident);
    if (exp == NULL) {
        eng->err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    if (values->count == 1) {
        eng->err = "NO_FIELDS";
        return ST_BAD_ARG;
    }
    struct Pending {
        const char *key;
        UpdateValue value;
    } pending[MAX_FIELDS];
    int pending_count = 0;
    for (int index = 0; index < values->count; index++) {
        const char *key = values->items[index].key;
        if (strcmp(key, "id") == 0) {
            continue;
        }
        pending[pending_count].key = key;
        status = dom_validate_update(key, values->items[index].value,
                                     &pending[pending_count].value, &err);
        if (status != ST_OK) {
            eng->err = err;
            return status;
        }
        pending_count++;
    }
    Experience before = *exp;
    for (int index = 0; index < pending_count; index++) {
        if (pending[index].value.textual) {
            memcpy(exp->status, pending[index].value.text,
                   strlen(pending[index].value.text) + 1);
        } else if (strcmp(pending[index].key, "cost") == 0) {
            exp->cost = pending[index].value.number;
        } else if (strcmp(pending[index].key, "slots") == 0) {
            exp->slots = pending[index].value.number;
        } else if (strcmp(pending[index].key, "duration") == 0) {
            exp->duration = pending[index].value.number;
        }
    }
    jrn_update(&eng->journal, &before);
    snprintf(out, cap, "OK UPDATE id=%s\n", ident);
    return ST_OK;
}

static StatusCode ops_remove(Engine *eng, const FieldMap *values, char *out, size_t cap) {
    static const char *const keys[] = {"id"};
    StatusCode status = ops_exact(eng, values, keys, 1);
    if (status != ST_OK) {
        return status;
    }
    char ident[ID_CAP];
    const char *err = NULL;
    status = lex_parse_word(ops_get(values, "id"), 1, 32, LEX_ID_ALPHABET, "BAD_ID",
                            ident, sizeof(ident), &err);
    if (status != ST_OK) {
        eng->err = err;
        return status;
    }
    Experience *exp = reg_find(&eng->reg, ident);
    if (exp == NULL) {
        eng->err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    Experience before = *exp;
    reg_remove(&eng->reg, ident);
    jrn_remove(&eng->journal, &before);
    snprintf(out, cap, "OK REMOVE id=%s\n", ident);
    return ST_OK;
}

static StatusCode ops_book(Engine *eng, const FieldMap *values, char *out, size_t cap) {
    static const char *const keys[] = {"id", "guests"};
    StatusCode status = ops_exact(eng, values, keys, 2);
    if (status != ST_OK) {
        return status;
    }
    char ident[ID_CAP];
    const char *err = NULL;
    status = lex_parse_word(ops_get(values, "id"), 1, 32, LEX_ID_ALPHABET, "BAD_ID",
                            ident, sizeof(ident), &err);
    if (status != ST_OK) {
        eng->err = err;
        return status;
    }
    int64_t guests = 0;
    status = lex_parse_range(ops_get(values, "guests"), 1, 20, &guests, &err);
    if (status != ST_OK) {
        eng->err = err;
        return status;
    }
    Experience *exp = reg_find(&eng->reg, ident);
    if (exp == NULL) {
        eng->err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    if (!dom_is_active(exp)) {
        eng->err = "PAUSED";
        return ST_BAD_ARG;
    }
    if (exp->slots < guests) {
        eng->err = "NO_SLOTS";
        return ST_BAD_ARG;
    }
    int64_t total = dom_apply_booking(exp, guests);
    jrn_book(&eng->journal, ident, guests, total);
    snprintf(out, cap, "OK BOOK id=%s guests=%" PRId64 " total=%" PRId64 " left=%" PRId64 "\n",
             ident, guests, total, exp->slots);
    return ST_OK;
}

static StatusCode ops_review(Engine *eng, const FieldMap *values, char *out, size_t cap) {
    static const char *const keys[] = {"id", "rating"};
    StatusCode status = ops_exact(eng, values, keys, 2);
    if (status != ST_OK) {
        return status;
    }
    char ident[ID_CAP];
    const char *err = NULL;
    status = lex_parse_word(ops_get(values, "id"), 1, 32, LEX_ID_ALPHABET, "BAD_ID",
                            ident, sizeof(ident), &err);
    if (status != ST_OK) {
        eng->err = err;
        return status;
    }
    int64_t rating = 0;
    status = lex_parse_range(ops_get(values, "rating"), 1, 5, &rating, &err);
    if (status != ST_OK) {
        eng->err = err;
        return status;
    }
    Experience *exp = reg_find(&eng->reg, ident);
    if (exp == NULL) {
        eng->err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    int64_t average = dom_add_review(exp, rating);
    jrn_review(&eng->journal, ident, rating);
    snprintf(out, cap, "OK REVIEW id=%s rating_bp=%" PRId64 " reviews=%" PRId64 "\n",
             ident, average, exp->rating_count);
    return ST_OK;
}

static StatusCode ops_rollback(Engine *eng, const FieldMap *values, char *out, size_t cap) {
    StatusCode status = ops_known(eng, values, OPS_ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t count = 1;
    if (ops_get(values, "n") != NULL) {
        const char *err = NULL;
        status = lex_parse_range(ops_get(values, "n"), 1, 100, &count, &err);
        if (status != ST_OK) {
            eng->err = err;
            return status;
        }
    }
    int undone = jrn_undo(&eng->reg, &eng->journal, (int)count);
    if (undone < 0) {
        eng->err = "NO_HISTORY";
        return ST_BAD_ARG;
    }
    snprintf(out, cap, "OK ROLLBACK undone=%d remaining=%d\n", undone, jrn_depth(&eng->journal));
    return ST_OK;
}

void ops_init(Engine *eng) {
    reg_init(&eng->reg);
    jrn_init(&eng->journal);
    eng->err = NULL;
}

bool ops_handles(const char *command) {
    return strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
           strcmp(command, "REMOVE") == 0 || strcmp(command, "BOOK") == 0 ||
           strcmp(command, "REVIEW") == 0 || strcmp(command, "ROLLBACK") == 0;
}

StatusCode ops_execute(Engine *eng, const char *command, const FieldMap *values,
                       char *out, size_t cap) {
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(eng, values, out, cap);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(eng, values, out, cap);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(eng, values, out, cap);
    }
    if (strcmp(command, "BOOK") == 0) {
        return ops_book(eng, values, out, cap);
    }
    if (strcmp(command, "REVIEW") == 0) {
        return ops_review(eng, values, out, cap);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(eng, values, out, cap);
    }
    eng->err = "UNKNOWN_CMD";
    return ST_BAD_ARG;
}
