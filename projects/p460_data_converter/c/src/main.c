#include "app.h"

void dispatch(Store *st, char tokens[MAX_TOKENS][MAX_TOKEN], int ntok, char *out) {
    char *argv[MAX_TOKENS];
    for (int pos = 1; pos < ntok; pos += 1) {
        argv[pos - 1] = tokens[pos];
    }
    int argc = ntok - 1;
    const char *cmd = tokens[0];
    if (strcmp(cmd, "DS") == 0) {
        cmd_ds(st, argv, argc, out);
    } else if (strcmp(cmd, "COL") == 0) {
        cmd_col(st, argv, argc, out);
    } else if (strcmp(cmd, "ROW") == 0) {
        cmd_row(st, argv, argc, out);
    } else if (strcmp(cmd, "SET") == 0) {
        cmd_set(st, argv, argc, out);
    } else if (strcmp(cmd, "DELROW") == 0) {
        cmd_delrow(st, argv, argc, out);
    } else if (strcmp(cmd, "CONV") == 0) {
        cmd_conv(st, argv, argc, out);
    } else if (strcmp(cmd, "SORT") == 0) {
        cmd_sort(st, argv, argc, out);
    } else if (strcmp(cmd, "TOP") == 0) {
        cmd_top(st, argv, argc, out);
    } else if (strcmp(cmd, "STAT") == 0) {
        cmd_stat(st, argv, argc, out);
    } else if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(st, argv, argc, out);
    } else {
        strcpy(out, "ERR SYNTAX");
    }
}

int main(void) {
    static Store state;
    static char out[OUT_CAP];
    char line[1024];
    store_init(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int ntok = tokenize_line(line, tokens);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, tokens, ntok, out);
        fputs(out, stdout);
        fputc('\n', stdout);
    }
    return 0;
}
