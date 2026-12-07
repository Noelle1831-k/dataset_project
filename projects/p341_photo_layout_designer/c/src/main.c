/* Command router and stdin -> stdout execution loop. */

#include "app.h"

static void print_ok(const char *code) {
    if (strcmp(code, "OK") == 0) {
        printf("OK\n");
    } else {
        printf("ERR %s\n", code);
    }
}

static void handle_canvas(Store *st, char **tokens, int ntok) {
    long long args[2];
    const char *code = NULL;
    if (ntok != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_args(tokens, 1, 3, args, 2)) {
        printf("ERR ARG\n");
        return;
    }
    code = do_canvas(st, args[0], args[1]);
    print_ok(code);
}

static void handle_create(Store *st, History *hist, char **tokens, int ntok) {
    long long args[7];
    Snapshot after;
    const char *code = NULL;
    if (ntok != 9) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_args(tokens, 2, 9, args, 7)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    code = do_create(st, tokens[1], args[0], args[1], args[2], args[3],
                     args[4], args[5], args[6]);
    if (strcmp(code, "OK") != 0) {
        print_ok(code);
        return;
    }
    snapshot_of(st, tokens[1], &after);
    {
        Snapshot before;
        memset(&before, 0, sizeof(before));
        history_record(hist, "create", &before, &after);
    }
    printf("OK\n");
}

static void handle_move(Store *st, History *hist, char **tokens, int ntok) {
    long long args[2];
    Snapshot before;
    Snapshot after;
    const char *code = NULL;
    if (ntok != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_args(tokens, 2, 4, args, 2)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    snapshot_of(st, tokens[1], &before);
    code = do_move(st, tokens[1], args[0], args[1]);
    if (strcmp(code, "OK") != 0) {
        print_ok(code);
        return;
    }
    snapshot_of(st, tokens[1], &after);
    history_record(hist, "move", &before, &after);
    printf("OK\n");
}

static void handle_resize(Store *st, History *hist, char **tokens, int ntok) {
    long long args[3];
    Snapshot before;
    Snapshot after;
    const char *code = NULL;
    if (ntok != 5) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_args(tokens, 2, 5, args, 3)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    snapshot_of(st, tokens[1], &before);
    code = do_resize(st, tokens[1], args[0], args[1], args[2]);
    if (strcmp(code, "OK") != 0) {
        print_ok(code);
        return;
    }
    snapshot_of(st, tokens[1], &after);
    history_record(hist, "resize", &before, &after);
    printf("OK\n");
}

static void handle_delete(Store *st, History *hist, char **tokens, int ntok) {
    Snapshot before;
    Snapshot after;
    const char *code = NULL;
    if (ntok != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    snapshot_of(st, tokens[1], &before);
    code = do_delete(st, tokens[1]);
    if (strcmp(code, "OK") != 0) {
        print_ok(code);
        return;
    }
    memset(&after, 0, sizeof(after));
    history_record(hist, "delete", &before, &after);
    printf("OK\n");
}

static void handle_undo(Store *st, History *hist, int ntok) {
    Entry entry;
    int found = 0;
    if (ntok != 1) {
        printf("ERR ARG\n");
        return;
    }
    found = history_take_undo(hist, &entry);
    if (!found) {
        found = history_take_redo(hist, &entry);
    }
    if (!found) {
        printf("ERR EMPTY\n");
        return;
    }
    history_apply(st, &entry);
    printf("OK\n");
}

static void handle_query(Store *st, char **tokens, int ntok) {
    long long args[2];
    if (ntok != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_args(tokens, 1, 3, args, 2)) {
        printf("ERR ARG\n");
        return;
    }
    query_point(st, args[0], args[1]);
}

static void handle_rank(Store *st, char **tokens, int ntok) {
    long long args[1];
    if (ntok != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_args(tokens, 1, 2, args, 1)) {
        printf("ERR ARG\n");
        return;
    }
    if (args[0] < 0 || args[0] > 1000) {
        printf("ERR RANGE\n");
        return;
    }
    rank_render(st, args[0]);
}

void dispatch(Store *st, History *hist, char **tokens, int ntok) {
    if (ntok < 1) {
        return;
    }
    if (strcmp(tokens[0], "CANVAS") == 0) {
        handle_canvas(st, tokens, ntok);
        return;
    }
    if (strcmp(tokens[0], "CREATE") == 0) {
        handle_create(st, hist, tokens, ntok);
        return;
    }
    if (strcmp(tokens[0], "MOVE") == 0) {
        handle_move(st, hist, tokens, ntok);
        return;
    }
    if (strcmp(tokens[0], "RESIZE") == 0) {
        handle_resize(st, hist, tokens, ntok);
        return;
    }
    if (strcmp(tokens[0], "DELETE") == 0) {
        handle_delete(st, hist, tokens, ntok);
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        handle_undo(st, hist, ntok);
        return;
    }
    if (strcmp(tokens[0], "LIST") == 0) {
        if (ntok != 1) {
            printf("ERR ARG\n");
            return;
        }
        query_list(st);
        return;
    }
    if (strcmp(tokens[0], "QUERY") == 0) {
        handle_query(st, tokens, ntok);
        return;
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        handle_rank(st, tokens, ntok);
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        if (ntok != 1) {
            printf("ERR ARG\n");
            return;
        }
        analytics_stats(st);
        return;
    }
    printf("ERR CMD\n");
}

void run_stream(FILE *stream) {
    Store st;
    History hist;
    char line[LINE_MAX];
    char *tokens[TOKEN_MAX];
    store_init(&st);
    history_init(&hist);
    while (fgets(line, LINE_MAX, stream) != NULL) {
        int ntok = split_line(line, tokens, TOKEN_MAX);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&st, &hist, tokens, ntok);
    }
}

int main(void) {
    run_stream(stdin);
    return 0;
}
