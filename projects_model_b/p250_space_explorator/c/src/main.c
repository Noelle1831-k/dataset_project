#include "common.h"

int main(void) {
    Engine engine;
    char line[1024];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tok;
        const char *err = NULL;
        if (!lex_line(line, &tok, &err)) {
            printf("%s\n", err);
            continue;
        }
        if (tok.cmd[0] == '\0') {
            continue;
        }
        if (strcmp(tok.cmd, "EXIT") == 0 || strcmp(tok.cmd, "QUIT") == 0) {
            break;
        }
        if (strcmp(tok.cmd, "FILTER") == 0) {
            srch_filter(&engine.reg, &tok);
            continue;
        }
        if (strcmp(tok.cmd, "LEADERBOARD") == 0) {
            srch_leaderboard(&engine.reg, &tok);
            continue;
        }
        if (!ops_handle(&engine, &tok)) {
            printf("ERR UNKNOWN_CMD\n");
        }
    }
    ops_free(&engine);
    return 0;
}
