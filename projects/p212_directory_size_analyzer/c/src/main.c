#include "app.h"

#define REPLY_TOTAL 128

static void do_add(Engine *engine, char *tokens[], int count) {
    if (count != 6) {
        printf("ERR ARGS\n");
        return;
    }
    long long id = 0;
    if (!parse_id(tokens[1], &id)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!valid_word(tokens[2], MAX_NAME)) {
        printf("ERR BAD_NAME\n");
        return;
    }
    long long size = 0;
    if (!parse_unsigned(tokens[3], MAX_BYTES, &size)) {
        printf("ERR BAD_SIZE\n");
        return;
    }
    if (!parse_owner(tokens[4])) {
        printf("ERR BAD_OWNER\n");
        return;
    }
    long long depth = 0;
    if (!parse_unsigned(tokens[5], MAX_DEPTH, &depth)) {
        printf("ERR BAD_DEPTH\n");
        return;
    }
    char reply[REPLY_TOTAL];
    apply_add(&engine->store, &engine->journal, id, tokens[2], size, tokens[4], (int)depth, reply, REPLY_TOTAL);
    printf("%s\n", reply);
}

static void do_update(Engine *engine, char *tokens[], int count) {
    if (count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    long long id = 0;
    if (!parse_id(tokens[1], &id)) {
        printf("ERR BAD_ID\n");
        return;
    }
    long long size = 0;
    if (!parse_unsigned(tokens[2], MAX_BYTES, &size)) {
        printf("ERR BAD_SIZE\n");
        return;
    }
    char reply[REPLY_TOTAL];
    apply_update(&engine->store, &engine->journal, id, size, reply, REPLY_TOTAL);
    printf("%s\n", reply);
}

static void do_delete(Engine *engine, char *tokens[], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    long long id = 0;
    if (!parse_id(tokens[1], &id)) {
        printf("ERR BAD_ID\n");
        return;
    }
    char reply[REPLY_TOTAL];
    apply_delete(&engine->store, &engine->journal, id, reply, REPLY_TOTAL);
    printf("%s\n", reply);
}

static void do_purge(Engine *engine, char *tokens[], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_owner(tokens[1])) {
        printf("ERR BAD_OWNER\n");
        return;
    }
    char reply[REPLY_TOTAL];
    apply_purge(&engine->store, &engine->journal, tokens[1], reply, REPLY_TOTAL);
    printf("%s\n", reply);
}

static void do_query(Engine *engine, char *tokens[], int count) {
    if (count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    long long low = 0;
    long long high = 0;
    if (!parse_bounds(tokens[1], tokens[2], &low, &high)) {
        printf("ERR BAD_RANGE\n");
        return;
    }
    if (strcmp(tokens[3], "*") != 0 && !parse_owner(tokens[3])) {
        printf("ERR BAD_OWNER\n");
        return;
    }
    Dir rows[MAX_DIRS];
    int hits = query_range(&engine->store, low, high, tokens[3], rows);
    printf("OK QUERY %d\n", hits);
    print_rows(rows, hits);
}

static void do_top(Engine *engine, char *tokens[], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    long long k = 0;
    if (!parse_unsigned(tokens[1], MAX_ID, &k) || k < 1) {
        printf("ERR BAD_K\n");
        return;
    }
    Dir rows[MAX_DIRS];
    int selected = top_k(&engine->store, k, rows);
    printf("OK TOP %d\n", selected);
    print_ranked(rows, selected);
}

static void dispatch(Engine *engine, char *tokens[], int count) {
    char *command = tokens[0];
    if (strcmp(command, "ADD") == 0) {
        do_add(engine, tokens, count);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        do_update(engine, tokens, count);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        do_delete(engine, tokens, count);
        return;
    }
    if (strcmp(command, "PURGE") == 0) {
        do_purge(engine, tokens, count);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        char reply[REPLY_TOTAL];
        history_replay(&engine->store, &engine->journal, reply, REPLY_TOTAL);
        printf("%s\n", reply);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        do_query(engine, tokens, count);
        return;
    }
    if (strcmp(command, "TOP") == 0) {
        do_top(engine, tokens, count);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        Stats values;
        compute_stats(&engine->store, &values);
        char reply[REPLY_TOTAL];
        format_stats(&values, reply, REPLY_TOTAL);
        printf("%s\n", reply);
        return;
    }
    printf("ERR UNKNOWN_CMD\n");
}

int main(void) {
    static Engine engine;
    engine.journal.limit = MAX_HISTORY;
    engine.journal.count = 0;
    engine.journal.dropped = 0;
    engine.store.count = 0;
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_CAP];
        int count = tokenize_line(line, tokens, TOKEN_CAP);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&engine, tokens, count);
    }
    return 0;
}
