#include "app.h"

static int expected_tokens(const char *command) {
    if (strcmp(command, "ADD") == 0) {
        return 6;
    }
    if (strcmp(command, "UPDATE") == 0) {
        return 4;
    }
    if (strcmp(command, "DEL") == 0) {
        return 2;
    }
    if (strcmp(command, "UNDO") == 0) {
        return 1;
    }
    if (strcmp(command, "LIST") == 0) {
        return 2;
    }
    if (strcmp(command, "RANK") == 0) {
        return 2;
    }
    if (strcmp(command, "STATS") == 0) {
        return 1;
    }
    if (strcmp(command, "TREND") == 0) {
        return 3;
    }
    return 0;
}

static void dispatch(App *app, char *tok[], int n) {
    const char *command = tok[0];
    int expected = expected_tokens(command);
    if (expected == 0) {
        printf("ERR UNKNOWN_CMD\n");
        return;
    }
    if (n != expected) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        handle_add(app, tok, n);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        handle_update(app, tok, n);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        handle_del(app, tok, n);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        handle_undo(app);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        handle_list(app, tok);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        handle_rank(app, tok);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        handle_stats(app);
        return;
    }
    handle_trend(app, tok);
}

int main(void) {
    static App app;
    char line[LINE_MAX];
    char *tok[MAX_TOKENS];
    store_init(&app);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int n = split_line(line, tok, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        if (strcmp(tok[0], "QUIT") == 0) {
            break;
        }
        dispatch(&app, tok, n);
    }
    return 0;
}
