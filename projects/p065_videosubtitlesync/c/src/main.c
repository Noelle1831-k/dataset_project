#include "app.h"

void dispatch(Store *store, UndoLog *log, TokenList *parts) {
    const char *command = parts->items[0];
    TokenList args;
    args.count = parts->count - 1;
    for (int i = 1; i < parts->count; i += 1) {
        memcpy(args.items[i - 1], parts->items[i], TOKEN_LEN);
    }
    if (strcmp(command, "LOAD") == 0) {
        cmd_load(store, log, &args);
    } else if (strcmp(command, "CUE") == 0) {
        cmd_cue(store, log, &args);
    } else if (strcmp(command, "SHIFT") == 0) {
        cmd_shift(store, log, &args);
    } else if (strcmp(command, "DRIFT") == 0) {
        cmd_drift(store, log, &args);
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(store, &args);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, &args);
    } else if (strcmp(command, "TOP") == 0) {
        cmd_top(store, &args);
    } else if (strcmp(command, "DROP") == 0) {
        cmd_drop(store, log, &args);
    } else if (strcmp(command, "UNDO") == 0) {
        if (args.count > 0) {
            printf("ERR ARGS\n");
        } else {
            undo_apply(log, store);
        }
    } else if (strcmp(command, "INFO") == 0) {
        if (store_active_count(store) == 0) {
            printf("INFO 0 0 0\n");
        } else {
            printf("INFO %d %lld\n", store_active_count(store), total_timeline(store));
        }
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Store store;
    UndoLog log;
    store_init(&store);
    undo_init(&log);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList parts;
        if (!tokenize_line(line, &parts)) {
            continue;
        }
        if (parts.count == 0) {
            continue;
        }
        if (strcmp(parts.items[0], "QUIT") == 0 || strcmp(parts.items[0], "EOF") == 0) {
            break;
        }
        dispatch(&store, &log, &parts);
    }
    undo_free(&log);
    store_free(&store);
    return 0;
}
