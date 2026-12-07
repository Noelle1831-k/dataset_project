#include "common.h"

static StatusCode route(char **tokens, int count, OpsEngine *engine, bool *stop)
{
    char *command = tokens[0];
    for (char *cursor = command; *cursor != '\0'; ++cursor) {
        *cursor = (char)toupper((unsigned char)*cursor);
    }
    char **args = count > 1 ? &tokens[1] : NULL;
    int arg_count = count - 1;
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (arg_count != 0) {
            return ST_BAD_SYNTAX;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(engine, args, arg_count);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(engine, args, arg_count);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(engine, args, arg_count);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(engine, args, arg_count);
    }
    if (strcmp(command, "FILTER") == 0) {
        return ops_filter(engine, args, arg_count);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return ops_leaderboard(engine, args, arg_count);
    }
    if (strcmp(command, "REPORT") == 0) {
        return ops_report(engine, args, arg_count);
    }
    return ST_UNKNOWN_CMD;
}

int main(void)
{
    Registry reg;
    JournalLog journal;
    OpsEngine engine;
    reg_init(&reg);
    StatusCode init_status = jrn_init(&journal);
    if (init_status != ST_OK) {
        printf("ERR %s\n", st_text(init_status));
        return 0;
    }
    ops_init(&engine, &reg, &journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[--length] = '\0';
        }
        char *tokens[MAX_TOKENS];
        int count = 0;
        StatusCode status = lex_split(line, tokens, MAX_TOKENS, &count);
        if (status != ST_OK) {
            printf("ERR %s\n", st_text(status));
            continue;
        }
        if (count == 0) {
            continue;
        }
        bool stop = false;
        status = route(tokens, count, &engine, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", st_text(status));
        }
        if (stop) {
            break;
        }
    }
    jrn_destroy(&journal);
    return 0;
}
