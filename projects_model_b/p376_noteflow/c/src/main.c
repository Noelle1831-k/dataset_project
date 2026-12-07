#include "common.h"

static int dispatch(Operations *ops, const char *raw, Output *output) {
    Token tokens[MAX_TOKENS];
    int count = lex_tokenize(raw, tokens, MAX_TOKENS);
    if (count < 0) return -1;
    if (count == 0) return 0;
    char command[TOKEN_CAP];
    memcpy(command, tokens[0], strlen(tokens[0]) + 1);
    for (size_t index = 0; command[index] != '\0'; index += 1) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) return 1;
    if (strcmp(command, "CREATE") == 0) {
        return ops_create(ops, tokens + 1, count - 1, output) == ST_OK ? 0 : -1;
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(ops, tokens + 1, count - 1, output) == ST_OK ? 0 : -1;
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(ops, tokens + 1, count - 1, output) == ST_OK ? 0 : -1;
    }
    if (strcmp(command, "LINK") == 0) {
        return ops_link(ops, tokens + 1, count - 1, output) == ST_OK ? 0 : -1;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(ops, tokens + 1, count - 1, output) == ST_OK ? 0 : -1;
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_filter(&ops->registry, tokens + 1, count - 1, output) == ST_OK ? 0 : -1;
    }
    if (strcmp(command, "INSPECT") == 0) {
        if (count != 2) {
            err_set("MISSING_ARGS");
            return -1;
        }
        char ident[25];
        if (!lex_parse_id(tokens[1], ident)) return -1;
        if (met_inspect(&ops->registry, ident, &output->lines[0]) != ST_OK) return -1;
        output->count = 1;
        return 0;
    }
    err_set("UNKNOWN_COMMAND");
    return -1;
}

int main(void) {
    static Operations engine;
    ops_init(&engine);
    char raw[2048];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Output output;
        output.count = 0;
        err_set("");
        int stop = dispatch(&engine, raw, &output);
        if (stop < 0) {
            printf("ERR %s\n", g_error_code);
            continue;
        }
        for (int index = 0; index < output.count; index += 1) {
            printf("%s\n", output.lines[index].text);
        }
        if (stop > 0) return 0;
    }
    return 0;
}
