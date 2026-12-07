#include "common.h"

static StatusCode route(OperationEngine *engine, const Token *token, char *out, size_t capacity) {
    if (strcmp(token->verb, "ADD") == 0) return ops_add(engine, token, out, capacity);
    if (strcmp(token->verb, "UPDATE") == 0) return ops_update(engine, token, out, capacity);
    if (strcmp(token->verb, "REMOVE") == 0) return ops_remove(engine, token, out, capacity);
    if (strcmp(token->verb, "ROLLBACK") == 0) return ops_rollback(engine, token, out, capacity);
    if (strcmp(token->verb, "FILTER") == 0) return srch_filter(engine->repo, token, out, capacity);
    if (strcmp(token->verb, "SCHEDULE") == 0) {
        return srch_schedule(engine->repo, token, out, capacity);
    }
    if (strcmp(token->verb, "REPORT") == 0) {
        MetricData data;
        met_calculate(engine->repo, &data);
        return met_render(&data, out, capacity);
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry repo;
    reg_init(&repo);
    char initial[TM_TEXT];
    if (reg_encode(&repo, initial, sizeof(initial)) != ST_OK) return 0;
    Journal journal;
    if (jrn_init(&journal, initial) != ST_OK) return 0;
    OperationEngine engine;
    ops_init(&engine, &repo, &journal);
    char line[1024];
    char output[TM_TEXT];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (lex_blank(line)) continue;
        Token token;
        StatusCode status = lex_tokenize(line, &token);
        if (status != ST_OK) {
            printf("ERR %s\n", st_name(status));
            continue;
        }
        if (strcmp(token.verb, "EXIT") == 0 || strcmp(token.verb, "QUIT") == 0) break;
        status = route(&engine, &token, output, sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        else printf("ERR %s\n", st_name(status));
    }
    jrn_free(&journal);
    return 0;
}
