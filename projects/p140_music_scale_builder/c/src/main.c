#include "app.h"

void dispatch(State *st, History *hist, const Tokens *t, const char *command) {
    if (strcmp(command, "CREATE") == 0) {
        mut_create(st, hist, t);
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        mut_add(st, hist, t);
        return;
    }
    if (strcmp(command, "SET") == 0) {
        mut_set(st, hist, t);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        mut_delete(st, hist, t);
        return;
    }
    if (strcmp(command, "RANGE") == 0) {
        mut_range(st, hist, t);
        return;
    }
    if (strcmp(command, "SHOW") == 0) {
        query_show(st, t);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        query_list(st, t);
        return;
    }
    if (strcmp(command, "TOP") == 0) {
        rank_top(st, t);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        analytics_stats(st, t);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        cmd_undo(st, hist, t);
        return;
    }
    out_err("SYNTAX");
}

static int read_line(char *line, int capacity) {
    if (fgets(line, capacity, stdin) == NULL) {
        return 0;
    }
    return 1;
}

int main(void) {
    State state;
    History history;
    state_init(&state);
    history.count = 0;
    char line[4096];
    while (read_line(line, (int)sizeof(line))) {
        Tokens tokens;
        int count = io_tokenize(line, &tokens);
        if (count == 0) {
            continue;
        }
        char command[MAX_TOKEN + 1];
        int length = (int)strlen(tokens.tok[0]);
        if (length > MAX_TOKEN) {
            length = MAX_TOKEN;
        }
        for (int index = 0; index < length; index += 1) {
            char ch = tokens.tok[0][index];
            if (ch >= 'a' && ch <= 'z') {
                ch = (char)(ch - 'a' + 'A');
            }
            command[index] = ch;
        }
        command[length] = '\0';
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&state, &history, &tokens, command);
    }
    return 0;
}
