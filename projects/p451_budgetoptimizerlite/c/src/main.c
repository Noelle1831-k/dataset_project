#include "app.h"

void route(Store *st, const Tokens *t) {
    char cmd[MAX_TOKEN];
    int i = 0;
    while (t->tok[0][i] != '\0' && i < MAX_TOKEN - 1) {
        char c = t->tok[0][i];
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        cmd[i] = c;
        i += 1;
    }
    cmd[i] = '\0';
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(st, t);
    } else if (strcmp(cmd, "SET") == 0) {
        cmd_set(st, t);
    } else if (strcmp(cmd, "DEL") == 0) {
        cmd_del(st, t);
    } else if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(st, t);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(st, t);
    } else if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(st, t);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(st, t);
    } else {
        printf("ERR SYNTAX\n");
    }
}

void exec_line(Store *st, const char *line) {
    if (line_blank(line)) {
        return;
    }
    if (line_comment(line)) {
        return;
    }
    Tokens t;
    tokenize_line(line, &t);
    if (t.count == 0) {
        return;
    }
    char head[MAX_TOKEN];
    int i = 0;
    while (t.tok[0][i] != '\0' && i < MAX_TOKEN - 1) {
        char c = t.tok[0][i];
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        head[i] = c;
        i += 1;
    }
    head[i] = '\0';
    if (strcmp(head, "QUIT") == 0 || strcmp(head, "EOF") == 0) {
        exit(0);
    }
    route(st, &t);
}

int main(void) {
    Store st;
    store_init(&st);
    char buffer[8192];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        size_t len = strlen(buffer);
        while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
            buffer[len - 1] = '\0';
            len -= 1;
        }
        exec_line(&st, buffer);
    }
    return 0;
}
