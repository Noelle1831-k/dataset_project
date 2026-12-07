#include "app.h"

void dispatch(Store *st, History *hist, const Tokens *tk, int *quit) {
    *quit = 0;
    const char *cmd = tk->tokens[0];
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(st, hist, tk);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        cmd_update(st, hist, tk);
    } else if (strcmp(cmd, "DEL") == 0) {
        cmd_del(st, hist, tk);
    } else if (strcmp(cmd, "APPROVE") == 0) {
        cmd_approve(st, hist, tk);
    } else if (strcmp(cmd, "REJECT") == 0) {
        cmd_reject(st, hist, tk);
    } else if (strcmp(cmd, "SETLIMIT") == 0) {
        cmd_setlimit(st, hist, tk);
    } else if (strcmp(cmd, "GET") == 0) {
        cmd_get(st, tk);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(st, tk);
    } else if (strcmp(cmd, "STATUS") == 0) {
        cmd_status(st, tk);
    } else if (strcmp(cmd, "BALANCE") == 0) {
        cmd_balance(st, tk);
    } else if (strcmp(cmd, "TOP") == 0) {
        cmd_top(st, tk);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(st, tk);
    } else if (strcmp(cmd, "WINDOW") == 0) {
        cmd_window(st, tk);
    } else if (strcmp(cmd, "HISTORY") == 0) {
        cmd_history(st, hist, tk);
    } else if (strcmp(cmd, "UNDO") == 0) {
        apply_undo(st, hist, tk);
    } else if (strcmp(cmd, "QUIT") == 0 || strcmp(cmd, "EOF") == 0) {
        *quit = 1;
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    char line[LINE_LEN];
    Store st;
    History hist;
    Tokens tk;
    store_init(&st);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (tokenize_line(line, &tk) == 0) {
            continue;
        }
        int quit = 0;
        dispatch(&st, &hist, &tk, &quit);
        if (quit != 0) {
            break;
        }
    }
    return 0;
}
