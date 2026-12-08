#include "common.h"

static int mutable_count(const FieldPair *fields, int npairs) {
    static const char *const kMutable[] = {"seed", "scale", "octaves", "contrast", "blend", "tiling"};
    int count = 0;
    for (size_t i = 0; i < sizeof kMutable / sizeof kMutable[0]; i += 1) {
        if (lex_field(fields, npairs, kMutable[i]) != NULL) {
            count += 1;
        }
    }
    return count;
}

void ops_init(OpsEngine *eng) {
    reg_init(&eng->reg);
    jrn_init(&eng->jrn);
}

StatusCode ops_define(OpsEngine *eng, const FieldPair *fields, int npairs) {
    const char *id = lex_field(fields, npairs, "id");
    if (id == NULL) {
        return ST_SYNTAX;
    }
    if (!lex_is_ident(id)) {
        return ST_BAD_ARG;
    }
    if (reg_get(&eng->reg, id) != NULL) {
        return ST_DUPLICATE;
    }
    Texture tex;
    StatusCode st = dom_build(id, fields, npairs, &tex);
    if (st != ST_OK) {
        return st;
    }
    st = jrn_push(&eng->jrn, &eng->reg);
    if (st != ST_OK) {
        return st;
    }
    return reg_add(&eng->reg, &tex);
}

StatusCode ops_update(OpsEngine *eng, const FieldPair *fields, int npairs) {
    const char *id = lex_field(fields, npairs, "id");
    if (id == NULL) {
        return ST_SYNTAX;
    }
    if (!lex_is_ident(id)) {
        return ST_BAD_ARG;
    }
    if (mutable_count(fields, npairs) == 0) {
        return ST_BAD_ARG;
    }
    const Texture *current = reg_get(&eng->reg, id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    Texture updated;
    StatusCode st = dom_apply(current, fields, npairs, &updated);
    if (st != ST_OK) {
        return st;
    }
    st = jrn_push(&eng->jrn, &eng->reg);
    if (st != ST_OK) {
        return st;
    }
    return reg_replace(&eng->reg, &updated);
}

StatusCode ops_remove(OpsEngine *eng, const FieldPair *fields, int npairs) {
    const char *id = lex_field(fields, npairs, "id");
    if (id == NULL) {
        return ST_SYNTAX;
    }
    if (!lex_is_ident(id)) {
        return ST_BAD_ARG;
    }
    if (reg_get(&eng->reg, id) == NULL) {
        return ST_NOT_FOUND;
    }
    StatusCode st = jrn_push(&eng->jrn, &eng->reg);
    if (st != ST_OK) {
        return st;
    }
    return reg_remove(&eng->reg, id, NULL);
}

StatusCode ops_rollback(OpsEngine *eng, const FieldPair *fields, int npairs) {
    const char *raw = lex_field(fields, npairs, "steps");
    if (raw == NULL) {
        return ST_SYNTAX;
    }
    int64_t steps = 0;
    StatusCode st = lex_decode_int("steps", raw, &steps);
    if (st != ST_OK) {
        return st;
    }
    if (steps > (int64_t)jrn_depth(&eng->jrn)) {
        return ST_ROLLBACK;
    }
    RegState restored;
    st = jrn_rollback(&eng->jrn, steps, &restored);
    if (st != ST_OK) {
        return st;
    }
    eng->reg = restored;
    return ST_OK;
}
