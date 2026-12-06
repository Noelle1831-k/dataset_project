#include "app.h"

static void dispatch(Store *st, History *hist, Tokens *tk) {
    char **args = tk->toks + 1;
    int argc = tk->count - 1;
    const char *cmd = tk->toks[0];

    if (strcmp(cmd, "EMP") == 0) {
        add_emp(st, args, argc, hist);
    } else if (strcmp(cmd, "TASK") == 0) {
        add_task(st, args, argc, hist);
    } else if (strcmp(cmd, "ASSIGN") == 0) {
        assign_task(st, args, argc, hist);
    } else if (strcmp(cmd, "MOVE") == 0) {
        move_task(st, args, argc, hist);
    } else if (strcmp(cmd, "PROG") == 0) {
        progress_task(st, args, argc, hist);
    } else if (strcmp(cmd, "REPORT") == 0) {
        report(st, args, argc);
    } else if (strcmp(cmd, "UNDO") == 0) {
        undo_last(st, hist);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    char line[MAX_LINE];
    Tokens tk;
    Store st;
    History hist;

    memset(&st, 0, sizeof(st));
    memset(&hist, 0, sizeof(hist));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        tokenize_line(line, &tk);
        if (tk.count == 0) {
            continue;
        }
        if (strcmp(tk.toks[0], "QUIT") == 0) {
            break;
        }
        dispatch(&st, &hist, &tk);
    }
    return 0;
}
