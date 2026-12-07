#include "app.h"

void dispatch(const Tokens *tokens, Store *st, History *hist) {
    const char *verb = tokens->tokens[0];
    if (strcmp(verb, "TEAM") == 0) {
        cmd_team(st, hist, tokens);
    } else if (strcmp(verb, "GAME") == 0) {
        cmd_game(st, hist, tokens);
    } else if (strcmp(verb, "UPDATE") == 0) {
        cmd_update(st, hist, tokens);
    } else if (strcmp(verb, "DEL") == 0) {
        cmd_del(st, hist, tokens);
    } else if (strcmp(verb, "UNDO") == 0) {
        cmd_undo(st, hist, tokens);
    } else if (strcmp(verb, "LIST") == 0) {
        cmd_list(st, tokens);
    } else if (strcmp(verb, "STATS") == 0) {
        cmd_stats(st, tokens);
    } else if (strcmp(verb, "RANK") == 0) {
        cmd_rank(st, tokens);
    } else {
        printf("ERR SYNTAX\n");
    }
}

static int read_line(char *buf, int cap) {
    int length = 0;
    bool any = false;
    int ch = 0;
    while ((ch = getchar()) != EOF) {
        any = true;
        if (ch == '\n') {
            break;
        }
        if (length < cap - 1) {
            buf[length] = (char)ch;
            length += 1;
        }
    }
    buf[length] = '\0';
    return any ? 1 : 0;
}

int main(void) {
    Store st;
    History hist;
    store_init(&st);
    history_init(&hist);
    static char line[LINE_LEN];
    while (read_line(line, LINE_LEN)) {
        Tokens tokens;
        int count = parse_line(line, &tokens);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens.tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&tokens, &st, &hist);
    }
    return 0;
}
