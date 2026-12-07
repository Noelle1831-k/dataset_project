#include "common.h"

static bool ops_is_update_field(const char *field) {
    for (int i = 0; i < UPDATE_FIELD_COUNT; ++i) {
        if (strcmp(UPDATE_FIELDS[i], field) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode ops_register(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault) {
    PairSet pairs;
    Entity ent;
    if (lex_parse_pairs(tokens, REGISTER_KEYS, REGISTER_KEY_COUNT, &pairs, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_require_keys(&pairs, REGISTER_KEYS, REGISTER_KEY_COUNT, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (dom_build_entity(&pairs, &ent, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_get(reg, ent.oid) != NULL) {
        fault_raise(fault, "DUP");
        return ST_BAD_ARG;
    }
    if (reg_is_full(reg)) {
        fault_raise(fault, "CAPACITY");
        return ST_BAD_ARG;
    }
    if (reg_insert(reg, &ent, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    jrn_record_insert(journal, ent.oid);
    printf("OK REGISTER id=%s count=%d\n", ent.oid, reg_size(reg));
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault) {
    PairSet pairs;
    char oid[ASTRA_MAX_ID + 1];
    FieldValue value;
    Entity patched;
    char rendered[ASTRA_MAX_ID + 1];
    const char *field;
    Entity *ent;
    if (lex_parse_pairs(tokens, UPDATE_KEYS, UPDATE_KEY_COUNT, &pairs, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_require_keys(&pairs, UPDATE_KEYS, UPDATE_KEY_COUNT, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_decode_id(pair_get(&pairs, "id"), oid, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    field = pair_get(&pairs, "field");
    if (!ops_is_update_field(field)) {
        fault_raise(fault, "ARG");
        return ST_BAD_ARG;
    }
    ent = reg_get(reg, oid);
    if (ent == NULL) {
        fault_raise(fault, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (dom_decode_field(field, pair_get(&pairs, "value"), &value, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (dom_apply_field(ent, field, &value, &patched, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    jrn_record_patch(journal, ent);
    if (reg_replace(reg, &patched, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    dom_render_value(&value, rendered, sizeof rendered);
    printf("OK UPDATE id=%s field=%s value=%s\n", oid, field, rendered);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault) {
    PairSet pairs;
    char oid[ASTRA_MAX_ID + 1];
    Entity removed;
    if (lex_parse_pairs(tokens, REMOVE_KEYS, REMOVE_KEY_COUNT, &pairs, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_require_keys(&pairs, REMOVE_KEYS, REMOVE_KEY_COUNT, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_decode_id(pair_get(&pairs, "id"), oid, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_get_const(reg, oid) == NULL) {
        fault_raise(fault, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (reg_drop(reg, oid, &removed, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    jrn_record_delete(journal, &removed);
    printf("OK REMOVE id=%s count=%d\n", oid, reg_size(reg));
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault) {
    return jrn_rollback(reg, journal, tokens, fault);
}
