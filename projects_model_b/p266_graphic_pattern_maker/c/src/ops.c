#include "common.h"

static const char *const ENTITY_KEYS[] = {"id", "motif", "scale", "rotation", "opacity", "blend", "tiles"};

StatusCode ops_define(Registry *reg, Journal *journal, const FieldSet *fields, char *out, size_t cap)
{
    StatusCode status = lex_reject_unknown(fields, ENTITY_KEYS, 7);
    if (status != ST_OK) return status;
    Pattern pattern;
    status = dom_build(fields, &pattern);
    if (status != ST_OK) return status;
    if (reg_find(reg, pattern.id) != NULL) return ST_EXISTS;
    status = jrn_capture(journal, reg);
    if (status != ST_OK) return status;
    reg_add(reg, &pattern);
    snprintf(out, cap, "OK DEFINE id=%s rev=%" PRId64 " score=%" PRId64 " alert=%s",
             pattern.id, pattern.rev, pattern.score, dom_alert(pattern.score, pattern.opacity));
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const FieldSet *fields, char *out, size_t cap)
{
    StatusCode status = lex_reject_unknown(fields, ENTITY_KEYS, 7);
    if (status != ST_OK) return status;
    const char *raw_id = lex_get(fields, "id");
    if (raw_id == NULL) return ST_BAD_ARG;
    char id[17];
    status = lex_id(raw_id, id);
    if (status != ST_OK) return status;
    if (fields->count == 1) return ST_BAD_ARG;
    Pattern *found = reg_find(reg, id);
    if (found == NULL) return ST_NOT_FOUND;
    const Pattern current = *found;
    char motif[12], blend[12];
    int64_t scale = current.scale, rotation = current.rotation;
    int64_t opacity = current.opacity, tiles = current.tiles;
    snprintf(motif, sizeof(motif), "%s", current.motif);
    snprintf(blend, sizeof(blend), "%s", current.blend);
    const char *raw = lex_get(fields, "motif");
    if (raw != NULL) {
        static const char *const choices[] = {"dot", "stripe", "wave", "grid"};
        status = lex_choice(raw, choices, 4, motif);
        if (status != ST_OK) return status;
    }
    raw = lex_get(fields, "blend");
    if (raw != NULL) {
        static const char *const choices[] = {"normal", "multiply", "screen"};
        status = lex_choice(raw, choices, 3, blend);
        if (status != ST_OK) return status;
    }
    if (lex_get(fields, "scale") != NULL) {
        status = lex_int(lex_get(fields, "scale"), 10, 1000, &scale);
        if (status != ST_OK) return status;
    }
    if (lex_get(fields, "rotation") != NULL) {
        status = lex_int(lex_get(fields, "rotation"), -180, 180, &rotation);
        if (status != ST_OK) return status;
    }
    if (lex_get(fields, "opacity") != NULL) {
        status = lex_int(lex_get(fields, "opacity"), 0, 10000, &opacity);
        if (status != ST_OK) return status;
    }
    if (lex_get(fields, "tiles") != NULL) {
        status = lex_int(lex_get(fields, "tiles"), 1, 64, &tiles);
        if (status != ST_OK) return status;
    }
    status = jrn_capture(journal, reg);
    if (status != ST_OK) return status;
    Pattern next;
    status = dom_revise(&current, motif, scale, rotation, opacity, blend, tiles, &next);
    if (status != ST_OK) return status;
    reg_replace(reg, &next);
    snprintf(out, cap, "OK UPDATE id=%s rev=%" PRId64 " score=%" PRId64 " alert=%s",
             next.id, next.rev, next.score, dom_alert(next.score, next.opacity));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const FieldSet *fields, char *out, size_t cap)
{
    static const char *const keys[] = {"id"};
    StatusCode status = lex_reject_unknown(fields, keys, 1);
    if (status != ST_OK) return status;
    const char *raw = lex_get(fields, "id");
    if (raw == NULL) return ST_BAD_ARG;
    char id[17];
    status = lex_id(raw, id);
    if (status != ST_OK) return status;
    if (reg_find(reg, id) == NULL) return ST_NOT_FOUND;
    status = jrn_capture(journal, reg);
    if (status != ST_OK) return status;
    reg_remove(reg, id);
    snprintf(out, cap, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const FieldSet *fields, char *out, size_t cap)
{
    static const char *const keys[] = {"steps"};
    StatusCode status = lex_reject_unknown(fields, keys, 1);
    if (status != ST_OK) return status;
    const char *raw = lex_get(fields, "steps");
    if (raw == NULL) return ST_BAD_ARG;
    int64_t steps = 0;
    status = lex_int(raw, 1, 100000, &steps);
    if (status != ST_OK) return status;
    status = jrn_rollback(journal, reg, steps);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " remaining=%" PRId64, steps, jrn_remaining(journal));
    return ST_OK;
}
