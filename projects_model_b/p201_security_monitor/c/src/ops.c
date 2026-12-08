#include "common.h"

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(OperationEngine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

const char *ops_register(OperationEngine *engine, const LexPairs *pairs, char *ack, size_t cap) {
    static const char *const required[] = {"id", "src", "dst", "proto", "bytes", "port"};
    const char *error = lex_require(pairs, required, 6, NULL, 0);
    char id[ID_TEXT_MAX], src[IP_TEXT_MAX], dst[IP_TEXT_MAX], proto[PROTO_TEXT_MAX];
    int64_t bytes = 0;
    int64_t port = 0;
    if (error != NULL) {
        return error;
    }
    if ((error = lex_validate_id(lex_get(pairs, "id"), id)) != NULL) {
        return error;
    }
    if ((error = lex_validate_ip(lex_get(pairs, "src"), src)) != NULL) {
        return error;
    }
    if ((error = lex_validate_ip(lex_get(pairs, "dst"), dst)) != NULL) {
        return error;
    }
    if ((error = lex_validate_proto(lex_get(pairs, "proto"), proto)) != NULL) {
        return error;
    }
    if ((error = lex_parse_int(lex_get(pairs, "bytes"), 0, 1000000000, &bytes)) != NULL) {
        return error;
    }
    if ((error = lex_parse_int(lex_get(pairs, "port"), 1, 65535, &port)) != NULL) {
        return error;
    }
    if (reg_find(&engine->registry, id) != NULL) {
        return "DUPLICATE";
    }
    Flow flow = dom_build(id, src, dst, proto, bytes, port);
    Snapshot snap = reg_snapshot(&engine->registry);
    jrn_record(&engine->journal, "REGISTER", id, &snap);
    snap_free(&snap);
    if (reg_add(&engine->registry, &flow) != ST_OK) {
        return "BAD_ARG";
    }
    dom_render_ack("REGISTER", &flow, ack, cap);
    return NULL;
}

const char *ops_update(OperationEngine *engine, const LexPairs *pairs, char *ack, size_t cap) {
    static const char *const required[] = {"id", "bytes"};
    const char *error = lex_require(pairs, required, 2, NULL, 0);
    char id[ID_TEXT_MAX];
    int64_t bytes = 0;
    if (error != NULL) {
        return error;
    }
    if ((error = lex_validate_id(lex_get(pairs, "id"), id)) != NULL) {
        return error;
    }
    if ((error = lex_parse_int(lex_get(pairs, "bytes"), 0, 1000000000, &bytes)) != NULL) {
        return error;
    }
    Flow *previous = reg_find(&engine->registry, id);
    if (previous == NULL) {
        return "NOT_FOUND";
    }
    Flow flow = *previous;
    dom_rescore(&flow, bytes);
    Snapshot snap = reg_snapshot(&engine->registry);
    jrn_record(&engine->journal, "UPDATE", id, &snap);
    snap_free(&snap);
    reg_replace(&engine->registry, &flow);
    dom_render_ack("UPDATE", &flow, ack, cap);
    return NULL;
}

const char *ops_remove(OperationEngine *engine, const LexPairs *pairs, char *ack, size_t cap) {
    static const char *const required[] = {"id"};
    const char *error = lex_require(pairs, required, 1, NULL, 0);
    char id[ID_TEXT_MAX];
    if (error != NULL) {
        return error;
    }
    if ((error = lex_validate_id(lex_get(pairs, "id"), id)) != NULL) {
        return error;
    }
    if (reg_find(&engine->registry, id) == NULL) {
        return "NOT_FOUND";
    }
    Snapshot snap = reg_snapshot(&engine->registry);
    jrn_record(&engine->journal, "REMOVE", id, &snap);
    snap_free(&snap);
    reg_remove(&engine->registry, id);
    snprintf(ack, cap, "OK REMOVE id=%s remaining=%d", id, reg_count(&engine->registry));
    return NULL;
}

const char *ops_rollback(OperationEngine *engine, const LexPairs *pairs, char *ack, size_t cap) {
    const char *error = lex_require(pairs, NULL, 0, NULL, 0);
    Snapshot restored;
    if (error != NULL) {
        return error;
    }
    memset(&restored, 0, sizeof restored);
    if (jrn_rollback(&engine->journal, &restored) == ST_EMPTY) {
        return "EMPTY_JOURNAL";
    }
    reg_restore(&engine->registry, &restored);
    snprintf(ack, cap, "OK ROLLBACK action=%s id=%s depth=%d", restored.action, restored.id,
             jrn_depth(&engine->journal));
    snap_free(&restored);
    return NULL;
}
