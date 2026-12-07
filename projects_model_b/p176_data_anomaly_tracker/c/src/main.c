#include "common.h"

static StatusCode dispatch(Engine *engine, const char *command, const Tokens *args, Output *output) {
    if (strcmp(command, "REGISTER") == 0) return ops_register(engine, args, output);
    if (strcmp(command, "SAMPLE") == 0) return ops_sample(engine, args, output);
    if (strcmp(command, "UPDATE") == 0) return ops_update(engine, args, output);
    if (strcmp(command, "REMOVE") == 0) return ops_remove(engine, args, output);
    if (strcmp(command, "FILTER") == 0) return srch_filter(&engine->registry, args, output);
    if (strcmp(command, "REPORT") == 0) return met_report(&engine->registry, args, output);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(engine, args, output);
    if (strcmp(command, "EXIT") == 0) {
        if (args->count != 0) return ST_BAD_ARG;
        return ST_OK;
    }
    return ST_UNKNOWN;
}

static void uppercase_first(const Tokens *tokens, char *command) {
    size_t index = 0;
    while (tokens->tokens[0][index] != '\0' && index + 1 < TOKEN_CAP) {
        command[index] = (char)toupper((unsigned char)tokens->tokens[0][index]);
        ++index;
    }
    command[index] = '\0';
}

int main(void) {
    Engine engine;
    reg_init(&engine.registry);
    jrn_init(&engine.journal);
    char raw[2048];
    bool running = true;
    while (running && fgets(raw, sizeof(raw), stdin) != NULL) {
        Tokens tokens;
        StatusCode status = lex_tokenize(raw, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
            continue;
        }
        if (tokens.count == 0) continue;
        Tokens args;
        args.count = tokens.count - 1;
        for (int index = 1; index < tokens.count; ++index) {
            snprintf(args.tokens[index - 1], TOKEN_CAP, "%s", tokens.tokens[index]);
        }
        Output output;
        output.count = 0;
        char command[TOKEN_CAP];
        uppercase_first(&tokens, command);
        status = dispatch(&engine, command, &args, &output);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
            continue;
        }
        for (int index = 0; index < output.count; ++index) printf("%s\n", output.lines[index]);
        if (strcmp(command, "EXIT") == 0) running = false;
    }
    jrn_clear(&engine.journal);
    reg_clear(&engine.registry);
    return 0;
}
