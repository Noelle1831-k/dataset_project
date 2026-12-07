#include "common.h"

static Response CLI_RESPONSE;

static char *trim_line(char *line)
{
    char *end;
    while (*line != '\0' && isspace((unsigned char)*line)) {
        ++line;
    }
    end = line + strlen(line);
    while (end > line && isspace((unsigned char)end[-1])) {
        --end;
    }
    end[0] = '\0';
    return line;
}

static StatusCode dispatch_command(OpsContext *engine, const char *command,
                                   const Pairs *pairs, Response *response)
{
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(engine, pairs, response);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(engine, pairs, response);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(engine, pairs, response);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(engine, pairs, response);
    }
    if (strcmp(command, "PREDICT") == 0) {
        return srch_forecast(engine->reg, pairs, response);
    }
    if (strcmp(command, "ROUTE") == 0) {
        return srch_route(engine->reg, pairs, response);
    }
    if (strcmp(command, "REPORT") == 0) {
        return srch_report(engine->reg, pairs, response);
    }
    return ST_UNKNOWN;
}

int main(void)
{
    Registry registry;
    JournalLog journal;
    OpsContext engine;
    char raw[8192];
    reg_init(&registry);
    jrn_init(&journal);
    engine.reg = &registry;
    engine.jrn = &journal;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char *line = trim_line(raw);
        TokenList tokens;
        Pairs pairs;
        StatusCode status;
        int i;
        if (line[0] == '\0') {
            continue;
        }
        status = lex_tokenize(line, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_error_name(status));
            continue;
        }
        if (strcmp(tokens.command, "EXIT") == 0 || strcmp(tokens.command, "QUIT") == 0) {
            if (tokens.count != 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            return 0;
        }
        status = lex_pairs(&tokens, &pairs);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_error_name(status));
            continue;
        }
        CLI_RESPONSE.count = 0;
        status = dispatch_command(&engine, tokens.command, &pairs, &CLI_RESPONSE);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_error_name(status));
            continue;
        }
        for (i = 0; i < CLI_RESPONSE.count; ++i) {
            puts(CLI_RESPONSE.lines[i]);
        }
    }
    return 0;
}
