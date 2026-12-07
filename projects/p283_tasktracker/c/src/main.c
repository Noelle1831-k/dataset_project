#include "app.h"

void dispatch(Store *store, History *history, char **parts, int nparts) {
    if (strcmp(parts[0], "ADD") == 0) {
        cmd_add(store, history, parts, nparts);
    } else if (strcmp(parts[0], "UPDATE") == 0) {
        cmd_update(store, history, parts, nparts);
    } else if (strcmp(parts[0], "DEL") == 0) {
        cmd_delete(store, history, parts, nparts);
    } else if (strcmp(parts[0], "PROGRESS") == 0) {
        cmd_progress(store, history, parts, nparts);
    } else if (strcmp(parts[0], "UNDO") == 0) {
        history_undo(history, store, parts, nparts);
    } else if (strcmp(parts[0], "LIST") == 0) {
        cmd_list(store, parts, nparts);
    } else if (strcmp(parts[0], "RANK") == 0) {
        cmd_rank(store, parts, nparts);
    } else if (strcmp(parts[0], "SCHEDULE") == 0) {
        cmd_schedule(store, parts, nparts);
    } else if (strcmp(parts[0], "STATS") == 0) {
        cmd_stats(store, parts, nparts);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
}

int main(void) {
    Store store;
    History history;
    char line[MAX_LINE];
    char *parts[MAX_TOKENS];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int nparts = tokenize_line(line, parts, MAX_TOKENS);
        if (nparts == 0) {
            continue;
        }
        if (strcmp(parts[0], "QUIT") == 0) {
            if (nparts == 1) {
                break;
            }
            printf("ERR ARGS\n");
            continue;
        }
        dispatch(&store, &history, parts, nparts);
    }
    return 0;
}
