#include "app.h"

static void upper(char *text) {
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

static void dispatch(Store *st, History *h, char *toks[], int nt) {
    char cmd[MAX_NAME + 1];
    strncpy(cmd, toks[0], MAX_NAME);
    cmd[MAX_NAME] = '\0';
    upper(cmd);
    if (strcmp(cmd, "CREATE") == 0) {
        cmd_create(st, h, toks, nt);
    } else if (strcmp(cmd, "ADD") == 0) {
        cmd_add(st, h, toks, nt);
    } else if (strcmp(cmd, "DEL") == 0) {
        cmd_del(st, h, toks, nt);
    } else if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(st, h, toks, nt);
    } else if (strcmp(cmd, "RANGE") == 0) {
        cmd_range(st, toks, nt);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(st, toks, nt);
    } else if (strcmp(cmd, "CORR") == 0) {
        cmd_corr(st, toks, nt);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(st, toks, nt);
    } else if (strcmp(cmd, "TOP") == 0) {
        cmd_top(st, toks, nt);
    } else {
        printf("%s\n", ERR_UNKNOWN);
    }
}

int main(void) {
    char line[MAX_LINE];
    char *toks[MAX_TOKENS];
    Store *st = store_instance();
    History hist;
    hist.count = 0;
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int nt = split_tokens(line, toks, MAX_TOKENS);
        if (nt == 0) {
            continue;
        }
        char head[MAX_NAME + 1];
        strncpy(head, toks[0], MAX_NAME);
        head[MAX_NAME] = '\0';
        upper(head);
        if (strcmp(head, "QUIT") == 0) {
            break;
        }
        dispatch(st, &hist, toks, nt);
    }
    return 0;
}
