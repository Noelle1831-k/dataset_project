#include "app.h"

static void dispatch(Store *store, History *history, char tokens[][MAX_TOKEN], int count) {
    const char *verb = tokens[0];
    char(*args)[MAX_TOKEN] = tokens + 1;
    int nargs = count - 1;
    Store before;
    const char *error = NULL;

    if (strcmp(verb, "ADD") == 0) {
        if (!store_snapshot(store, &before)) {
            printf("ERR FULL\n");
            return;
        }
        error = do_add(store, args, nargs);
        if (error != NULL) {
            printf("ERR %s\n", error);
            store_free(&before);
            return;
        }
        history_push(history, &before);
        printf("OK ADD %s\n", args[0]);
        return;
    }
    if (strcmp(verb, "UPD") == 0) {
        if (!store_snapshot(store, &before)) {
            printf("ERR FULL\n");
            return;
        }
        error = do_update(store, args, nargs);
        if (error != NULL) {
            printf("ERR %s\n", error);
            store_free(&before);
            return;
        }
        history_push(history, &before);
        printf("OK UPD %s\n", args[0]);
        return;
    }
    if (strcmp(verb, "DEL") == 0) {
        if (!store_snapshot(store, &before)) {
            printf("ERR FULL\n");
            return;
        }
        error = do_delete(store, args, nargs);
        if (error != NULL) {
            printf("ERR %s\n", error);
            store_free(&before);
            return;
        }
        history_push(history, &before);
        printf("OK DEL %s\n", args[0]);
        return;
    }
    if (strcmp(verb, "SCHED") == 0) {
        if (!store_snapshot(store, &before)) {
            printf("ERR FULL\n");
            return;
        }
        error = do_schedule(store, args, nargs);
        if (error != NULL) {
            printf("ERR %s\n", error);
            store_free(&before);
            return;
        }
        history_push(history, &before);
        const Task *task = store_find(store, args[0]);
        printf("OK SCHED %s %d\n", args[0], task->start);
        return;
    }
    if (strcmp(verb, "LIST") == 0) {
        render_list(store, args, nargs);
        return;
    }
    if (strcmp(verb, "TOP") == 0) {
        render_top(store, args, nargs);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (nargs != 0) {
            printf("ERR ARGS\n");
            return;
        }
        render_stats(store);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (nargs != 0) {
            printf("ERR ARGS\n");
            return;
        }
        if (history_undo(history, store)) {
            printf("OK UNDO\n");
        } else {
            printf("ERR EMPTY\n");
        }
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[512];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    store_free(&store);
    history_free(&history);
    return 0;
}
