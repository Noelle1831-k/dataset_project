#include "common.h"

int main(void) {
    Engine engine;
    char line[LINE_CAP];
    char *tokens[TOKEN_MAX];
    if (!reg_init(&engine.registry)) {
        return 0;
    }
    if (!jrn_init(&engine.journal)) {
        reg_free(&engine.registry);
        return 0;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *start = line;
        char *end;
        while (*start != '\0' && isspace((unsigned char)*start)) {
            start++;
        }
        end = start + strlen(start);
        while (end > start && isspace((unsigned char)end[-1])) {
            end--;
        }
        *end = '\0';
        if (*start == '\0') {
            continue;
        }
        int count = lex_tokenize(start, tokens, TOKEN_MAX);
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        lex_upper(tokens[0]);
        const char *command = tokens[0];
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0 ||
                strcmp(command, "EOF") == 0) {
            if (count > 1) {
                printf("ERR SYNTAX\n");
            }
            break;
        }
        if (strcmp(command, "CREATE") == 0) {
            ops_create(&engine, tokens + 1, count - 1);
        } else if (strcmp(command, "SPEND") == 0) {
            ops_spend(&engine, tokens + 1, count - 1);
        } else if (strcmp(command, "UPDATE") == 0) {
            ops_update(&engine, tokens + 1, count - 1);
        } else if (strcmp(command, "REMOVE") == 0) {
            ops_remove(&engine, tokens + 1, count - 1);
        } else if (strcmp(command, "FILTER") == 0) {
            srch_filter(&engine.registry, tokens + 1, count - 1);
        } else if (strcmp(command, "REPORT") == 0) {
            if (count == 1) {
                met_report(&engine.registry);
            } else {
                printf("ERR SYNTAX\n");
            }
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ops_rollback(&engine, tokens + 1, count - 1);
        } else {
            printf("ERR SYNTAX\n");
        }
    }
    jrn_free(&engine.journal);
    reg_free(&engine.registry);
    return 0;
}
