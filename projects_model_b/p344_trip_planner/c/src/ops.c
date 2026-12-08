#include "common.h"

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(OperationEngine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

void ops_register(OperationEngine *engine, char tokens[][MAX_TOKEN], int count) {
    Route route;
    if (dom_parse_route(tokens, count, &route) != ST_OK) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (reg_contains(&engine->registry, route.id)) {
        printf("ERR EXISTS\n");
        return;
    }
    Route empty;
    memset(&empty, 0, sizeof(empty));
    reg_put(&engine->registry, &route);
    jrn_record(&engine->journal, 0, &empty, &route);
    printf("OK REGISTER %s\n", route.id);
}

void ops_update(OperationEngine *engine, char tokens[][MAX_TOKEN], int count) {
    RouteUpdate fields;
    if (dom_parse_update(tokens, count, &fields) != ST_OK) {
        printf("ERR BAD_ARG\n");
        return;
    }
    int index = reg_find(&engine->registry, tokens[0]);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Route old = engine->registry.items[index];
    Route fresh = dom_apply_update(&old, &fields);
    reg_put(&engine->registry, &fresh);
    jrn_record(&engine->journal, 1, &old, &fresh);
    printf("OK UPDATE %s\n", tokens[0]);
}

void ops_remove(OperationEngine *engine, char tokens[][MAX_TOKEN], int count) {
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int index = reg_find(&engine->registry, tokens[0]);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Route old = engine->registry.items[index];
    reg_remove(&engine->registry, tokens[0]);
    jrn_record(&engine->journal, 1, &old, &old);
    printf("OK REMOVE %s\n", tokens[0]);
}

void ops_rollback(OperationEngine *engine, char tokens[][MAX_TOKEN], int count) {
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int64_t steps;
    if (lex_integer(tokens[0], 1, 100, &steps) != ST_OK) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if ((size_t)steps > jrn_size(&engine->journal)) {
        printf("ERR EMPTY\n");
        return;
    }
    int64_t actual = jrn_rollback(&engine->journal, &engine->registry, steps);
    printf("OK ROLLBACK %" PRId64 "\n", actual);
}
