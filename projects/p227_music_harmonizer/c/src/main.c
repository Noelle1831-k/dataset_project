#include "app.h"

static void handle_add(Store *store, History *history,
                       char tokens[][TOKEN_SIZE], int count) {
    if (count != 6) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    int root = parse_root(tokens[2]);
    if (root < 0) {
        printf("ERR ROOT\n");
        return;
    }
    int mode = parse_mode(tokens[3]);
    if (mode < 0) {
        printf("ERR MODE\n");
        return;
    }
    int tempo = 0;
    if (!parse_int(tokens[4], &tempo)) {
        printf("ERR NUMBER\n");
        return;
    }
    int level = 0;
    if (!parse_int(tokens[5], &level)) {
        printf("ERR NUMBER\n");
        return;
    }
    history_push(history, store);
    const char *error = add_track(store, tokens[1], root, mode, tempo, level);
    if (error != NULL) {
        history_drop_last(history);
        printf("%s\n", error);
        return;
    }
    printf("ADDED %s\n", tokens[1]);
}

static void handle_note(Store *store, History *history,
                        char tokens[][TOKEN_SIZE], int count) {
    if (count != 4) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    int pitch = 0;
    if (!parse_int(tokens[2], &pitch)) {
        printf("ERR NUMBER\n");
        return;
    }
    int duration = 0;
    if (!parse_int(tokens[3], &duration)) {
        printf("ERR NUMBER\n");
        return;
    }
    if (pitch < 0 || pitch > 127) {
        printf("ERR PITCH\n");
        return;
    }
    if (duration < 1 || duration > 16) {
        printf("ERR DURATION\n");
        return;
    }
    history_push(history, store);
    const char *error = add_note(store, tokens[1], pitch, duration);
    if (error != NULL) {
        history_drop_last(history);
        printf("%s\n", error);
        return;
    }
    Track *track = store_find(store, tokens[1]);
    printf("NOTED %s %d\n", tokens[1], track->note_count);
}

static void handle_harmonize(Store *store, History *history,
                             char tokens[][TOKEN_SIZE], int count) {
    if (count != 3) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    int style = parse_style(tokens[2]);
    if (style < 0) {
        printf("ERR STYLE\n");
        return;
    }
    history_push(history, store);
    HarmonyResult result = harmonize_track(store, tokens[1], style);
    if (result.error != NULL) {
        history_drop_last(history);
        printf("%s\n", result.error);
        return;
    }
    printf("HARMONY %s %s %d %d %d\n", tokens[1], style_name(style),
           result.count, result.coverage, result.score);
}

static void handle_set(Store *store, History *history,
                       char tokens[][TOKEN_SIZE], int count) {
    if (count != 4) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    int field = parse_field(tokens[2]);
    if (field < 0) {
        printf("ERR FIELD\n");
        return;
    }
    int value = 0;
    if (field == 2) {
        value = parse_root(tokens[3]);
        if (value < 0) {
            printf("ERR ROOT\n");
            return;
        }
    } else if (field == 3) {
        value = parse_mode(tokens[3]);
        if (value < 0) {
            printf("ERR MODE\n");
            return;
        }
    } else if (!parse_int(tokens[3], &value)) {
        printf("ERR NUMBER\n");
        return;
    }
    history_push(history, store);
    const char *error = update_track(store, tokens[1], field, value);
    if (error != NULL) {
        history_drop_last(history);
        printf("%s\n", error);
        return;
    }
    char buffer[ID_SIZE];
    const char *normalized = normalized_set(field, value, buffer, sizeof(buffer));
    printf("SET %s %s %s\n", tokens[1], field_name(field), normalized);
}

static void handle_delete(Store *store, History *history,
                          char tokens[][TOKEN_SIZE], int count) {
    if (count != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    history_push(history, store);
    const char *error = delete_track(store, tokens[1]);
    if (error != NULL) {
        history_drop_last(history);
        printf("%s\n", error);
        return;
    }
    printf("DELETED %s\n", tokens[1]);
}

static void handle_list(Store *store, char tokens[][TOKEN_SIZE], int count) {
    if (count == 1 || (count == 2 && strcmp(tokens[1], "ALL") == 0)) {
        query_all(store);
        return;
    }
    if (count < 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (strcmp(tokens[1], "STATS") == 0) {
        if (count != 2) {
            printf("ERR ARG_COUNT\n");
            return;
        }
        stats_print(store);
        return;
    }
    if (strcmp(tokens[1], "TOP") == 0) {
        if (count != 3) {
            printf("ERR ARG_COUNT\n");
            return;
        }
        int limit = 0;
        if (!parse_int(tokens[2], &limit)) {
            printf("ERR NUMBER\n");
            return;
        }
        if (limit <= 0) {
            printf("ERR VALUE\n");
            return;
        }
        ranking_print(store, limit);
        return;
    }
    if (strcmp(tokens[1], "FILTER") == 0) {
        if (count != 3) {
            printf("ERR ARG_COUNT\n");
            return;
        }
        int minimum = 0;
        if (!parse_int(tokens[2], &minimum)) {
            printf("ERR NUMBER\n");
            return;
        }
        if (minimum < 0 || minimum > 100) {
            printf("ERR LEVEL\n");
            return;
        }
        query_filter(store, minimum);
        return;
    }
    if (strcmp(tokens[1], "SHOW") == 0) {
        if (count != 3) {
            printf("ERR ARG_COUNT\n");
            return;
        }
        if (!valid_id(tokens[2])) {
            printf("ERR ID\n");
            return;
        }
        if (!query_show(store, tokens[2])) {
            printf("ERR NOT_FOUND\n");
        }
        return;
    }
    if (count > 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    printf("ERR SUBCOMMAND\n");
}

static void execute(char tokens[][TOKEN_SIZE], int count, Store *store,
                    History *history) {
    if (strcmp(tokens[0], "ADD") == 0) {
        handle_add(store, history, tokens, count);
    } else if (strcmp(tokens[0], "NOTE") == 0) {
        handle_note(store, history, tokens, count);
    } else if (strcmp(tokens[0], "HARMONIZE") == 0) {
        handle_harmonize(store, history, tokens, count);
    } else if (strcmp(tokens[0], "SET") == 0) {
        handle_set(store, history, tokens, count);
    } else if (strcmp(tokens[0], "DEL") == 0) {
        handle_delete(store, history, tokens, count);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARG_COUNT\n");
            return;
        }
        int depth = history_undo(history, store);
        if (depth < 0) {
            printf("ERR UNDO_EMPTY\n");
            return;
        }
        printf("UNDONE %d\n", depth);
    } else if (strcmp(tokens[0], "LIST") == 0) {
        handle_list(store, tokens, count);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[LINE_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_SIZE];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        execute(tokens, count, &store, &history);
    }
    history_free(&history);
    return 0;
}
