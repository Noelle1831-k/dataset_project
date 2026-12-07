/* stdin -> stdout dispatcher and execution loop for the caption engine. */

#include "app.h"
#include <ctype.h>

int dispatch(Store *store, History *history, const char *cmd,
             char args[][MAX_TOKEN], int nargs) {
    if (strcmp(cmd, "ADD") == 0 || strcmp(cmd, "SEG") == 0 ||
        strcmp(cmd, "GEN") == 0 || strcmp(cmd, "DEL") == 0) {
        return apply_mutation(store, history, cmd, args, nargs);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        return handle_undo(store, history);
    }
    if (strcmp(cmd, "LIST") == 0) {
        return handle_list(store, args, nargs);
    }
    if (strcmp(cmd, "TOP") == 0) {
        return handle_top(store, args, nargs);
    }
    if (strcmp(cmd, "STATS") == 0) {
        return handle_stats(store, args, nargs);
    }
    printf("ERR SYNTAX\n");
    return 0;
}

int main(void) {
    Store store;
    History history;
    char line[4096];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char cmd[MAX_TOKEN];
        strcpy(cmd, tokens[0]);
        for (size_t i = 0; cmd[i] != '\0'; i += 1) {
            cmd[i] = (char)toupper((unsigned char)cmd[i]);
        }
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, cmd, tokens + 1, count - 1);
    }
    return 0;
}
