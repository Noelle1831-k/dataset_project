#include "app.h"

static void uppercase(char *text) {
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
        i += 1;
    }
}

void dispatch(Store *store, History *history, char tokens[][TOKEN_LEN],
              int count) {
    char cmd[TOKEN_LEN];
    snprintf(cmd, TOKEN_LEN, "%s", tokens[0]);
    uppercase(cmd);
    char *args[TOKEN_MAX];
    int argc = count - 1;
    int i = 0;
    while (i < argc) {
        args[i] = tokens[i + 1];
        i += 1;
    }
    if (strcmp(cmd, "ADD") == 0) {
        apply_add(store, history, args, argc);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        apply_update(store, history, args, argc);
    } else if (strcmp(cmd, "MITIGATE") == 0) {
        apply_mitigate(store, history, args, argc);
    } else if (strcmp(cmd, "DEL") == 0) {
        apply_delete(store, history, args, argc);
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (argc > 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        char action[STATUS_LEN];
        char aid[ID_LEN];
        if (!history_undo(history, store, action, aid)) {
            printf("ERR UNDO_EMPTY\n");
            return;
        }
        printf("OK UNDO %s %s\n", action, aid);
    } else if (strcmp(cmd, "SHOW") == 0) {
        apply_show(store, args, argc);
    } else if (strcmp(cmd, "QUERY") == 0) {
        apply_query(store, args, argc);
    } else if (strcmp(cmd, "TOP") == 0) {
        apply_top(store, args, argc);
    } else if (strcmp(cmd, "STATS") == 0) {
        if (argc > 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        char line[512];
        stats_line(store, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(cmd, "LOG") == 0) {
        if (argc > 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        history_log(history);
    } else {
        printf("ERR SYNTAX\n");
    }
}

void run(void) {
    Store store;
    memset(&store, 0, sizeof(store));
    History history;
    history_init(&history);
    char line[512];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char tokens[TOKEN_MAX][TOKEN_LEN];
        int count = 0;
        if (!tokenize(line, tokens, &count)) {
            continue;
        }
        if (tokens[0][0] == '#') {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    history_free(&history);
}

int main(void) {
    run();
    return 0;
}
