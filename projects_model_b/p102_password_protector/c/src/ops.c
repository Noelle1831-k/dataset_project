#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, JournalLog *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

bool ops_register(OperationEngine *engine, const LexParsed *parsed) {
    const char *required[] = {"id", "service", "upper", "lower", "digits",
                              "symbols", "age"};
    const char *ident = lex_get(parsed, "id");
    const char *service = lex_get(parsed, "service");
    int64_t upper;
    int64_t lower;
    int64_t digits;
    int64_t symbols;
    int64_t age;
    Record record;
    Record *previous;
    const char *verdict;
    if (!lex_require_keys(parsed, required, 7, NULL, 0)) {
        return false;
    }
    if (!dom_valid_label(ident, 32) || !dom_valid_label(service, 24)) {
        err_set(ST_BAD_ARG, "ARG");
        return false;
    }
    if (reg_has_active(engine->registry, ident)) {
        err_set(ST_EXISTS, "EXISTS");
        return false;
    }
    if (!lex_int_field(parsed, "upper", 0, DOM_MAX_LENGTH, &upper) ||
        !lex_int_field(parsed, "lower", 0, DOM_MAX_LENGTH, &lower) ||
        !lex_int_field(parsed, "digits", 0, DOM_MAX_LENGTH, &digits) ||
        !lex_int_field(parsed, "symbols", 0, DOM_MAX_LENGTH, &symbols) ||
        !lex_int_field(parsed, "age", 0, DOM_MAX_AGE, &age)) {
        return false;
    }
    if (!dom_build_record(ident, service, upper, lower, digits, symbols, age, 1,
                          &record)) {
        return false;
    }
    previous = reg_get_any(engine->registry, ident);
    if (!jrn_capture(engine->journal, "REGISTER", ident, previous)) {
        return false;
    }
    if (!reg_put(engine->registry, &record)) {
        return false;
    }
    verdict = dom_policy_ok(&record) ? "OK" : "FAIL";
    printf("OK REGISTER id=%s score=%" PRId64 " status=%s version=1 policy=%s\n",
           ident, record.score, record.status, verdict);
    return true;
}

bool ops_update(OperationEngine *engine, const LexParsed *parsed) {
    const char *required[] = {"id"};
    const char *optional[] = {"service", "upper", "lower", "digits", "symbols",
                              "age"};
    const char *ident = lex_get(parsed, "id");
    const char *service;
    Record *old;
    Record record;
    int64_t upper;
    int64_t lower;
    int64_t digits;
    int64_t symbols;
    int64_t age;
    int index;
    bool changed = false;
    const char *verdict;
    if (!lex_require_keys(parsed, required, 1, optional, 6)) {
        return false;
    }
    if (!dom_valid_label(ident, 32)) {
        err_set(ST_BAD_ARG, "ARG");
        return false;
    }
    for (index = 0; index < 6; ++index) {
        if (lex_get(parsed, optional[index]) != NULL) {
            changed = true;
        }
    }
    if (!changed) {
        err_set(ST_BAD_ARG, "ARG");
        return false;
    }
    old = reg_get_active(engine->registry, ident);
    if (old == NULL) {
        return false;
    }
    service = lex_get(parsed, "service");
    if (service == NULL) {
        service = old->service;
    }
    if (!dom_valid_label(service, 24)) {
        err_set(ST_BAD_ARG, "ARG");
        return false;
    }
    upper = old->upper;
    lower = old->lower;
    digits = old->digits;
    symbols = old->symbols;
    age = old->age;
    if (lex_get(parsed, "upper") != NULL &&
        !lex_int_field(parsed, "upper", 0, DOM_MAX_LENGTH, &upper)) {
        return false;
    }
    if (lex_get(parsed, "lower") != NULL &&
        !lex_int_field(parsed, "lower", 0, DOM_MAX_LENGTH, &lower)) {
        return false;
    }
    if (lex_get(parsed, "digits") != NULL &&
        !lex_int_field(parsed, "digits", 0, DOM_MAX_LENGTH, &digits)) {
        return false;
    }
    if (lex_get(parsed, "symbols") != NULL &&
        !lex_int_field(parsed, "symbols", 0, DOM_MAX_LENGTH, &symbols)) {
        return false;
    }
    if (lex_get(parsed, "age") != NULL &&
        !lex_int_field(parsed, "age", 0, DOM_MAX_AGE, &age)) {
        return false;
    }
    if (!dom_build_record(ident, service, upper, lower, digits, symbols, age,
                          old->version + 1, &record)) {
        return false;
    }
    if (!jrn_capture(engine->journal, "UPDATE", ident, old)) {
        return false;
    }
    if (!reg_put(engine->registry, &record)) {
        return false;
    }
    verdict = dom_policy_ok(&record) ? "OK" : "FAIL";
    printf("OK UPDATE id=%s score=%" PRId64 " status=%s version=%" PRId64
           " policy=%s\n", ident, record.score, record.status, record.version,
           verdict);
    return true;
}

bool ops_remove(OperationEngine *engine, const LexParsed *parsed) {
    const char *required[] = {"id"};
    const char *ident = lex_get(parsed, "id");
    Record *row;
    Record archived;
    if (!lex_require_keys(parsed, required, 1, NULL, 0)) {
        return false;
    }
    if (!dom_valid_label(ident, 32)) {
        err_set(ST_BAD_ARG, "ARG");
        return false;
    }
    row = reg_get_active(engine->registry, ident);
    if (row == NULL) {
        return false;
    }
    archived = *row;
    archived.active = false;
    if (!jrn_capture(engine->journal, "REMOVE", ident, row)) {
        return false;
    }
    if (!reg_put(engine->registry, &archived)) {
        return false;
    }
    printf("OK REMOVE id=%s\n", ident);
    return true;
}

bool ops_rollback(OperationEngine *engine, const LexParsed *parsed) {
    const char *required[] = {"n"};
    int64_t steps;
    int64_t done = 0;
    if (!lex_require_keys(parsed, required, 1, NULL, 0) ||
        !lex_int_field(parsed, "n", 1, 10000, &steps)) {
        return false;
    }
    if (!jrn_rollback(engine->journal, engine->registry, steps, &done)) {
        return false;
    }
    printf("OK ROLLBACK steps=%" PRId64 "\n", done);
    return true;
}
