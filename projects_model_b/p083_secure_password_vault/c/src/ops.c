#include "common.h"

StatusCode ops_ensure_keys(const Args *args, const char *const *required, int required_n,
                           const char *const *optional, int optional_n) {
    for (int i = 0; i < args->count; ++i) {
        bool known = false;
        for (int j = 0; j < required_n; ++j) known = known || !strcmp(args->keys[i], required[j]);
        for (int j = 0; j < optional_n; ++j) known = known || !strcmp(args->keys[i], optional[j]);
        if (!known) return ST_BAD_ARG;
    }
    for (int j = 0; j < required_n; ++j) {
        if (!arg_get(args, required[j])) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode ops_register(Registry *reg, Journal *jrn, const Args *args, Lines *lines) {
    const char *required[] = {"id", "vault", "service", "secret"};
    StatusCode status = ops_ensure_keys(args, required, 4, NULL, 0);
    if (status != ST_OK) return status;
    const char *ident = arg_get(args, "id");
    const char *vault = arg_get(args, "vault");
    const char *service = arg_get(args, "service");
    const char *secret = arg_get(args, "secret");
    if (!lex_valid_id(ident) || !lex_valid_vault(vault)) return ST_BAD_ARG;
    if (!lex_valid_service(service) || !lex_valid_secret(secret)) return ST_BAD_ARG;
    if (reg_contains(reg, ident)) return ST_EXISTS;
    Entry entry;
    dom_make_entry(&entry, ident, vault, service, secret, 1);
    reg_add(reg, &entry);
    jrn_note_register(jrn, &entry);
    reg_bump(reg);
    lines->count = 0;
    snprintf(lines->text[0], LINE_CAP,
             "OK REGISTERED id=%s strength=%" PRId64 " grade=%s version=1",
             ident, entry.strength, entry.grade);
    lines->count = 1;
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *jrn, const Args *args, Lines *lines) {
    const char *required[] = {"id", "secret"};
    const char *optional[] = {"service"};
    StatusCode status = ops_ensure_keys(args, required, 2, optional, 1);
    if (status != ST_OK) return status;
    const char *ident = arg_get(args, "id");
    const char *secret = arg_get(args, "secret");
    if (!lex_valid_id(ident) || !lex_valid_secret(secret)) return ST_BAD_ARG;
    Entry *before = reg_get(reg, ident);
    if (!before) return ST_NOT_FOUND;
    const char *service = arg_get(args, "service");
    if (!service) service = before->service;
    if (!lex_valid_service(service)) return ST_BAD_ARG;
    Entry fresh;
    dom_make_entry(&fresh, ident, before->vault, service, secret, before->version + 1);
    jrn_note_update(jrn, before);
    reg_replace(reg, &fresh);
    reg_bump(reg);
    lines->count = 0;
    snprintf(lines->text[0], LINE_CAP,
             "OK UPDATED id=%s strength=%" PRId64 " grade=%s version=%" PRId64,
             ident, fresh.strength, fresh.grade, fresh.version);
    lines->count = 1;
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *jrn, const Args *args, Lines *lines) {
    const char *required[] = {"id"};
    StatusCode status = ops_ensure_keys(args, required, 1, NULL, 0);
    if (status != ST_OK) return status;
    const char *ident = arg_get(args, "id");
    if (!lex_valid_id(ident)) return ST_BAD_ARG;
    Entry *before = reg_get(reg, ident);
    if (!before) return ST_NOT_FOUND;
    jrn_note_remove(jrn, before);
    reg_drop(reg, ident);
    reg_bump(reg);
    lines->count = 0;
    snprintf(lines->text[0], LINE_CAP, "OK REMOVED id=%s", ident);
    lines->count = 1;
    return ST_OK;
}

StatusCode ops_analyze(const Registry *reg, const Args *args, Lines *lines) {
    const char *required[] = {"id"};
    StatusCode status = ops_ensure_keys(args, required, 1, NULL, 0);
    if (status != ST_OK) return status;
    const char *ident = arg_get(args, "id");
    if (!lex_valid_id(ident)) return ST_BAD_ARG;
    int index = reg_find(reg, ident);
    if (index < 0) return ST_NOT_FOUND;
    const Entry *entry = &reg->entries[index];
    Analysis facts;
    dom_analyze(entry->secret, &facts);
    lines->count = 0;
    snprintf(lines->text[0], LINE_CAP,
             "OK ANALYZE id=%s length=%" PRId64 " classes=%" PRId64
             " unique=%" PRId64 " repeats=%" PRId64 " common=%" PRId64
             " strength=%" PRId64 " grade=%s version=%" PRId64,
             ident, facts.length, facts.classes, facts.unique, facts.repeats,
             facts.common, facts.strength, facts.grade, entry->version);
    lines->count = 1;
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *jrn, const Args *args, Lines *lines) {
    const char *required[] = {"steps"};
    StatusCode status = ops_ensure_keys(args, required, 1, NULL, 0);
    if (status != ST_OK) return status;
    int64_t steps = 0;
    if (!lex_parse_bounded(arg_get(args, "steps"), 1, 1000, &steps)) return ST_BAD_ARG;
    if (jrn_size(jrn) == 0) return ST_EMPTY;
    int applied = jrn_rollback(jrn, reg, steps);
    reg_bump(reg);
    lines->count = 0;
    snprintf(lines->text[0], LINE_CAP,
             "OK ROLLBACK reverted=%d revision=%" PRId64, applied, reg->revision);
    lines->count = 1;
    return ST_OK;
}
