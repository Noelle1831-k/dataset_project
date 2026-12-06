#include "app.h"

static char line_buf[LINE_MAX_BUF];

int run_cli(void) {
    Store st;
    History h;
    char *parts[MAX_PARTS];
    store_init(&st);
    history_clear(&h);
    while (fgets(line_buf, LINE_MAX_BUF, stdin) != NULL) {
        int nparts = split_line(line_buf, parts, MAX_PARTS);
        if (nparts == 0) {
            continue;
        }
        char *cmd = parts[0];
        if (strcmp(cmd, "QUIT") == 0 || strcmp(cmd, "EOF") == 0) {
            break;
        }
        if (strcmp(cmd, "ADD_EXP") == 0) {
            cmd_add_exp(&st, &h, parts, nparts);
        } else if (strcmp(cmd, "ADD_TRIAL") == 0) {
            cmd_add_trial(&st, &h, parts, nparts);
        } else if (strcmp(cmd, "SET_STATE") == 0) {
            cmd_set_state(&st, &h, parts, nparts);
        } else if (strcmp(cmd, "UNDO") == 0) {
            cmd_undo(&st, &h, parts, nparts);
        } else if (strcmp(cmd, "LIST_EXP") == 0) {
            cmd_list_exp(&st, parts, nparts);
        } else if (strcmp(cmd, "TOP_EXP") == 0) {
            cmd_top_exp(&st, parts, nparts);
        } else if (strcmp(cmd, "STATS") == 0) {
            cmd_stats(&st, parts, nparts);
        } else if (strcmp(cmd, "RESET") == 0) {
            cmd_reset(&st, &h);
        } else {
            printf("ERR UNKNOWN\n");
        }
    }
    return 0;
}

int main(void) {
    return run_cli();
}
