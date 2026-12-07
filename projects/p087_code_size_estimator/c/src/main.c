#include "app.h"

static void run_add(Store *store, History *history, char *parts[], int count) {
    const char *err = NULL;
    Snapshot before;
    Snapshot after;
    if (history->batch_active) {
        err = apply_add(store, parts, count);
        if (err != NULL) {
            printf("ERR %s\n", err);
            return;
        }
        history_note_batch(history);
        printf("OK ADD %s\n", parts[1]);
        return;
    }
    store_snapshot(store, &before);
    err = apply_add(store, parts, count);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    store_snapshot(store, &after);
    history_record(history, "ADD", &before, &after);
    printf("OK ADD %s\n", parts[1]);
}

static void run_set(Store *store, History *history, char *parts[], int count) {
    const char *err = NULL;
    Snapshot before;
    Snapshot after;
    if (history->batch_active) {
        err = apply_set(store, parts, count);
        if (err != NULL) {
            printf("ERR %s\n", err);
            return;
        }
        history_note_batch(history);
        printf("OK SET %s\n", parts[1]);
        return;
    }
    store_snapshot(store, &before);
    err = apply_set(store, parts, count);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    store_snapshot(store, &after);
    history_record(history, "SET", &before, &after);
    printf("OK SET %s\n", parts[1]);
}

static void run_del(Store *store, History *history, char *parts[], int count) {
    const char *err = NULL;
    Snapshot before;
    Snapshot after;
    if (history->batch_active) {
        err = apply_del(store, parts, count);
        if (err != NULL) {
            printf("ERR %s\n", err);
            return;
        }
        history_note_batch(history);
        printf("OK DEL %s\n", parts[1]);
        return;
    }
    store_snapshot(store, &before);
    err = apply_del(store, parts, count);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    store_snapshot(store, &after);
    history_record(history, "DEL", &before, &after);
    printf("OK DEL %s\n", parts[1]);
}

static void do_list(Store *store, char *parts[], int count) {
    FilterArgs filter;
    FileEntry picked[MAX_FILES];
    char buffer[4096];
    const char *err = parse_filter(parts, count, &filter);
    int total = 0;
    int index = 0;
    size_t used = 0;
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    total = query_collect(store, filter.lang, filter.kind, picked, MAX_FILES);
    if (total == 0) {
        printf("OK LIST 0\n");
        return;
    }
    used = (size_t)snprintf(buffer, sizeof(buffer), "OK LIST %d", total);
    for (index = 0; index < total && used + 32 < sizeof(buffer); index += 1) {
        used += (size_t)snprintf(buffer + used, sizeof(buffer) - used,
                                 " %s", picked[index].id);
    }
    printf("%s\n", buffer);
}

static void do_rank(Store *store, char *parts[], int count) {
    RankArgs args;
    FileEntry picked[MAX_FILES];
    char buffer[4096];
    const char *err = parse_rank(parts, count, &args);
    int total = 0;
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    total = rank_entries(store, args.k, args.metric, picked, MAX_FILES);
    format_rank(picked, total, args.metric, buffer, sizeof(buffer));
    printf("%s\n", buffer);
}

static void do_stats(Store *store, char *parts[], int count) {
    FilterArgs filter;
    FileEntry picked[MAX_FILES];
    Summary summary;
    char buffer[512];
    const char *err = parse_filter(parts, count, &filter);
    int total = 0;
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    total = query_collect(store, filter.lang, filter.kind, picked, MAX_FILES);
    compute_stats(picked, total, &summary);
    format_stats(&summary, buffer, sizeof(buffer));
    printf("%s\n", buffer);
}

static void do_batch(Store *store, History *history, char *parts[], int count) {
    char action[16];
    const char *err = parse_batch(parts, count, action, sizeof(action));
    int moved = 0;
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    if (strcmp(action, "BEGIN") == 0) {
        if (!history_begin(history, store)) {
            printf("ERR BATCH\n");
            return;
        }
        printf("OK BATCH BEGIN\n");
        return;
    }
    if (strcmp(action, "COMMIT") == 0) {
        moved = history_commit(history, store);
        if (moved < 0) {
            printf("ERR NO_BATCH\n");
            return;
        }
        printf("OK BATCH COMMIT %d\n", moved);
        return;
    }
    moved = history_rollback(history, store);
    if (moved < 0) {
        printf("ERR NO_BATCH\n");
        return;
    }
    printf("OK BATCH ROLLBACK %d\n", moved);
}

static void do_history(Store *store, History *history, char *parts[], int count) {
    int undos = 0;
    int redos = 0;
    int moved = 0;
    if (strcmp(parts[0], "HISTORY") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        printf("OK HISTORY undo=%d redo=%d last=%s\n",
               history->pos, history->len - history->pos, history->last);
        return;
    }
    if (history->batch_active) {
        printf("ERR BATCH\n");
        return;
    }
    {
        const char *err = parse_count(parts, count, &moved);
        if (err != NULL) {
            printf("ERR %s\n", err);
            return;
        }
    }
    if (strcmp(parts[0], "UNDO") == 0) {
        undos = history_undo(history, store, moved);
        if (undos == 0) {
            printf("ERR NO_UNDO\n");
            return;
        }
        printf("OK UNDO %d\n", undos);
        return;
    }
    redos = history_redo(history, store, moved);
    if (redos == 0) {
        printf("ERR NO_REDO\n");
        return;
    }
    printf("OK REDO %d\n", redos);
}

static void dispatch(char *parts[], int count, Store *store, History *history) {
    const char *cmd = parts[0];
    if (strcmp(cmd, "ADD") == 0) {
        run_add(store, history, parts, count);
    } else if (strcmp(cmd, "SET") == 0) {
        run_set(store, history, parts, count);
    } else if (strcmp(cmd, "DEL") == 0) {
        run_del(store, history, parts, count);
    } else if (strcmp(cmd, "LIST") == 0) {
        do_list(store, parts, count);
    } else if (strcmp(cmd, "RANK") == 0) {
        do_rank(store, parts, count);
    } else if (strcmp(cmd, "STATS") == 0) {
        do_stats(store, parts, count);
    } else if (strcmp(cmd, "BATCH") == 0) {
        do_batch(store, history, parts, count);
    } else if (strcmp(cmd, "UNDO") == 0 || strcmp(cmd, "REDO") == 0) {
        do_history(store, history, parts, count);
    } else if (strcmp(cmd, "HISTORY") == 0) {
        do_history(store, history, parts, count);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Store store;
    History *history = history_create();
    char line[LINE_SIZE];
    char *parts[MAX_TOKENS];
    int count = 0;
    if (history == NULL) {
        return 0;
    }
    store_init(&store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        count = split_line(line, parts, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(parts[0], "QUIT") == 0) {
            break;
        }
        dispatch(parts, count, &store, history);
    }
    history_free(history);
    return 0;
}
