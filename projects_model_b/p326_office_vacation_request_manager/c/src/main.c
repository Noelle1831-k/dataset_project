#include "common.h"

static bool known_command(const char *command) {
    static const char *commands[] = {
        "REGISTER", "REQUEST", "DECIDE", "CANCEL", "ROLLBACK", "FILTER", "REPORT"
    };
    for (size_t i = 0; i < sizeof(commands) / sizeof(commands[0]); ++i) {
        if (strcmp(command, commands[i]) == 0) return true;
    }
    return false;
}

static StatusCode dispatch(Engine *engine, const Tokens *tokens, const Args *args) {
    if (strcmp(tokens->command, "REGISTER") == 0) return ops_register(engine, args);
    if (strcmp(tokens->command, "REQUEST") == 0) return ops_request(engine, args);
    if (strcmp(tokens->command, "DECIDE") == 0) return ops_decide(engine, args);
    if (strcmp(tokens->command, "CANCEL") == 0) return ops_cancel(engine, args);
    if (strcmp(tokens->command, "ROLLBACK") == 0) return ops_rollback(engine, args);
    if (strcmp(tokens->command, "FILTER") == 0) return srch_filter(&engine->registry, args);
    return met_report(&engine->registry, args);
}

int main(void) {
    Engine *engine = (Engine *)calloc(1, sizeof(Engine));
    if (engine == NULL) return 1;
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        StatusCode status = lex_tokenize(line, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        if (tokens.blank) continue;
        if (strcmp(tokens.command, "EXIT") == 0 ||
            strcmp(tokens.command, "QUIT") == 0) {
            if (tokens.raw_count > 0) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        if (!known_command(tokens.command)) {
            printf("ERR UNKNOWN\n");
            continue;
        }
        Args args;
        status = lex_parse_args(&tokens, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        status = dispatch(engine, &tokens, &args);
        if (status != ST_OK) printf("ERR %s\n", st_code(status));
    }
    free(engine);
    return 0;
}
