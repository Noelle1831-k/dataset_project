#include "app.h"

#include <stdio.h>
#include <string.h>

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void handle_add(Store *store, History *history, char **tokens, int count) {
    if (count != 6) {
        emit_error("BAD_ARG");
        return;
    }
    ShotInput values;
    if (!parser_parse_shot(&tokens[1], 5, &values)) {
        emit_error("BAD_ARG");
        return;
    }
    const char *error = mutation_add(store, history, &values);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    printf("OK ADD %s\n", values.id);
}

static void handle_update(Store *store, History *history, char **tokens, int count) {
    if (count != 6) {
        emit_error("BAD_ARG");
        return;
    }
    ShotInput values;
    if (!parser_parse_shot(&tokens[1], 5, &values)) {
        emit_error("BAD_ARG");
        return;
    }
    const char *error = mutation_update(store, history, &values);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    printf("OK UPDATE %s\n", values.id);
}

static void handle_delete(Store *store, History *history, char **tokens, int count) {
    if (count != 2 || !parser_valid_name(tokens[1])) {
        emit_error("BAD_ARG");
        return;
    }
    const char *error = mutation_delete(store, history, tokens[1]);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    printf("OK DEL %s\n", tokens[1]);
}

static void handle_undo(Store *store, History *history, int count) {
    if (count != 1) {
        emit_error("BAD_ARG");
        return;
    }
    HistoryEntry entry;
    if (!history_undo(store, history, &entry)) {
        emit_error("NO_HISTORY");
        return;
    }
    printf("UNDO %s %s\n", entry.kind, entry.id);
}

static void handle_list(Store *store, char **tokens, int count) {
    if (count != 3) {
        emit_error("BAD_ARG");
        return;
    }
    int status = parser_parse_status(tokens[2]);
    bool player_valid = strcmp(tokens[1], "*") == 0 || parser_valid_name(tokens[1]);
    if (!player_valid || status < 0) {
        emit_error("BAD_ARG");
        return;
    }
    query_list(store, tokens[1], status);
}

static void handle_rank(Store *store, char **tokens, int count) {
    if (count != 3) {
        emit_error("BAD_ARG");
        return;
    }
    int metric = parser_parse_metric(tokens[1]);
    int top_n = 0;
    if (metric < 0 || !parser_parse_uint(tokens[2], 1, 50, &top_n)) {
        emit_error("BAD_ARG");
        return;
    }
    ranking_print(store, metric, top_n);
}

static void handle_stats(Store *store, char **tokens, int count) {
    if (count > 2) {
        emit_error("BAD_ARG");
        return;
    }
    const char *scope = count == 1 ? "*" : tokens[1];
    if (strcmp(scope, "*") != 0 && !parser_valid_name(scope)) {
        emit_error("BAD_ARG");
        return;
    }
    ShotStats stats;
    if (!analytics_scope_stats(store, scope, &stats)) {
        emit_error("NOT_FOUND");
        return;
    }
    analytics_print(scope, &stats);
}

static void dispatch(Store *store, History *history, char **tokens, int count) {
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0) {
        handle_add(store, history, tokens, count);
    } else if (strcmp(command, "UPDATE") == 0) {
        handle_update(store, history, tokens, count);
    } else if (strcmp(command, "DEL") == 0) {
        handle_delete(store, history, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(store, history, count);
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(store, tokens, count);
    } else if (strcmp(command, "RANK") == 0) {
        handle_rank(store, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(store, tokens, count);
    } else {
        emit_error("BAD_CMD");
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[APP_MAX_TOKENS];
        int count = parser_tokenize(line, tokens, APP_MAX_TOKENS);
        if (count < 0) {
            emit_error("BAD_ARG");
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                return 0;
            }
            emit_error("BAD_ARG");
            continue;
        }
        dispatch(&store, &history, tokens, count);
    }
    return 0;
}
