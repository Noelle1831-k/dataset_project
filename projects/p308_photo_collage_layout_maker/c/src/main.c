#include "app.h"

static void handle_line(State *st, const Tokens *ts) {
    char cmd[TOKEN_MAX];
    upper_command(ts->tok[0], cmd);
    if (mutations_apply(st, cmd, ts)) {
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        history_handle(st, ts);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        query_handle(st, ts);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        ranking_handle(st, ts);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        stats_handle(st, ts);
        return;
    }
    if (strcmp(cmd, "EXPORT") == 0) {
        export_handle(st, ts);
        return;
    }
    printf("ERR E_CMD\n");
}

static State g_state;

int main(void) {
    state_new(&g_state);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens ts;
        if (parse_line(line, &ts) == 0) {
            continue;
        }
        char cmd[TOKEN_MAX];
        upper_command(ts.tok[0], cmd);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        handle_line(&g_state, &ts);
    }
    return 0;
}
