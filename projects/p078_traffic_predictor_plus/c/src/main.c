#include "app.h"

typedef struct {
    Store store;
    UndoStack undo;
} Engine;

static void handle_rank(Engine *engine, char *tokens[], int count) {
    if (!check_arity(count, 3)) {
        printf("ERR ARG\n");
        return;
    }
    int k = 0;
    int hour = 0;
    if (!parse_bounded(tokens[1], 1, 1000, &k) ||
        !parse_bounded(tokens[2], 0, 23, &hour)) {
        printf("ERR RANGE\n");
        return;
    }
    char lines[MAX_SEGMENTS + 1][MAX_LINE];
    int produced = format_rank(&engine->store, k, hour, lines, MAX_SEGMENTS + 1);
    int i = 0;
    while (i < produced) {
        printf("%s\n", lines[i]);
        i += 1;
    }
}

static void handle_route(Engine *engine, char *tokens[], int count) {
    if (!check_arity(count, 4)) {
        printf("ERR ARG\n");
        return;
    }
    const char *source = tokens[1];
    const char *target = tokens[2];
    if (!valid_id(source) || !valid_id(target)) {
        printf("ERR BADID\n");
        return;
    }
    int hour = 0;
    if (!parse_bounded(tokens[3], 0, 23, &hour)) {
        printf("ERR RANGE\n");
        return;
    }
    char path[MAX_PATH][MAX_ID + 1];
    int path_len = 0;
    long long cost = 0;
    int hops = 0;
    if (!shortest_path(&engine->store, source, target, hour, &cost, &hops, path,
                       &path_len)) {
        printf("ROUTE NOPATH\n");
        return;
    }
    printf("ROUTE %lld %d ", cost, hops);
    int i = 0;
    while (i < path_len) {
        if (i > 0) {
            printf("-");
        }
        printf("%s", path[i]);
        i += 1;
    }
    printf("\n");
}

static void handle_pred(Engine *engine, char *tokens[], int count) {
    if (!check_arity(count, 3)) {
        printf("ERR ARG\n");
        return;
    }
    const char *sid = tokens[1];
    if (!valid_id(sid)) {
        printf("ERR BADID\n");
        return;
    }
    Segment *seg = store_get(&engine->store, sid);
    if (seg == NULL) {
        printf("ERR NOID\n");
        return;
    }
    int hour = 0;
    if (!parse_bounded(tokens[2], 0, 23, &hour)) {
        printf("ERR RANGE\n");
        return;
    }
    printf("PRED %s %d\n", sid, predict_score(seg, hour));
}

static void handle(Engine *engine, char *tokens[], int count) {
    const char *command = tokens[0];
    char out[MAX_LINE];
    if (strcmp(command, "ADD") == 0) {
        cmd_add(&engine->store, &engine->undo, tokens, count, out, sizeof out);
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "OBS") == 0) {
        cmd_obs(&engine->store, &engine->undo, tokens, count, out, sizeof out);
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "INC") == 0) {
        cmd_inc(&engine->store, &engine->undo, tokens, count, out, sizeof out);
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "PRED") == 0) {
        handle_pred(engine, tokens, count);
        return;
    }
    if (strcmp(command, "ROUTE") == 0) {
        handle_route(engine, tokens, count);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        handle_rank(engine, tokens, count);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (!check_arity(count, 2)) {
            printf("ERR ARG\n");
            return;
        }
        int hour = 0;
        if (!parse_bounded(tokens[1], 0, 23, &hour)) {
            printf("ERR RANGE\n");
            return;
        }
        format_stats(&engine->store, hour, out, sizeof out);
        printf("%s\n", out);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (!check_arity(count, 1)) {
            printf("ERR ARG\n");
            return;
        }
        Store restored;
        if (!undo_pop(&engine->undo, &restored)) {
            printf("ERR STATE\n");
            return;
        }
        engine->store = restored;
        printf("OK UNDO\n");
        return;
    }
    printf("ERR PARSE\n");
}

int main(void) {
    Engine engine;
    store_init(&engine.store);
    undo_init(&engine.undo);
    char line[512];
    while (fgets(line, sizeof line, stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        handle(&engine, tokens, count);
    }
    undo_free(&engine.undo);
    return 0;
}
