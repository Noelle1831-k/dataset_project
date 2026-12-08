#include "common.h"

static StatusCode dispatch(const char *command, TokenList *args, Registry *reg, Engine *engine) {
    if (strcmp(command, "REGISTER") == 0) return ops_register(engine, args);
    if (strcmp(command, "UPGRADE") == 0) return ops_upgrade(engine, args);
    if (strcmp(command, "DEPLOY") == 0) return ops_deploy(engine, args);
    if (strcmp(command, "ENGAGE") == 0) return ops_engage(engine, args);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(engine, args);
    if (strcmp(command, "FILTER") == 0) return srch_filter(reg, args);
    if (strcmp(command, "REPORT") == 0) {
        if (args->count != 0) return ST_SYNTAX;
        met_report(reg, engine);
        return ST_OK;
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry registry;
    Journal journal;
    Engine engine;
    reg_init(&registry);
    if (!jrn_init(&journal)) return 0;
    ops_init(&engine, &registry, &journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens, args;
        if (lex_tokenize(line, &tokens) != ST_OK) { printf("ERR SYNTAX\n"); continue; }
        if (tokens.count == 0) continue;
        char command[32];
        lex_split(&tokens, command, &args);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) { printf("BYE\n"); break; }
        StatusCode status = dispatch(command, &args, &registry, &engine);
        if (status != ST_OK) printf("ERR %s\n", st_name(status));
    }
    jrn_free(&journal);
    return 0;
}
