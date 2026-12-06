#include "app.h"

static void handle_plan(FILE *output, const Store *store, const Tokens *tokens) {
    if (tokens->count != 5) {
        fprintf(output, "ERR ARG_COUNT\n");
        return;
    }
    const char *source = tokens->tokens[1];
    const char *destination = tokens->tokens[2];
    if (!valid_id(source) || !valid_id(destination)) {
        fprintf(output, "ERR BAD_ID\n");
        return;
    }
    int criterion = criterion_from_text(tokens->tokens[3]);
    if (criterion < 0) {
        fprintf(output, "ERR BAD_METRIC\n");
        return;
    }
    int hops = 0;
    if (!parse_integer(tokens->tokens[4], &hops)) {
        fprintf(output, "ERR BAD_INT\n");
        return;
    }
    if (!in_range(hops, 0, MAX_HOPS)) {
        fprintf(output, "ERR RANGE\n");
        return;
    }
    if (!store_has_stop(store, source) || !store_has_stop(store, destination)) {
        fprintf(output, "ERR NO_STOP\n");
        return;
    }
    PlanState state;
    if (!plan_journey(store, source, destination, criterion, hops, &state)) {
        fprintf(output, "ERR NO_PATH\n");
        return;
    }
    char joined[256];
    size_t used = 0;
    if (state.path_len == 0) {
        copy_id(joined, "-");
    } else {
        for (int index = 0; index < state.path_len; index += 1) {
            if (index > 0) {
                joined[used] = '+';
                used += 1;
            }
            size_t length = strlen(state.path[index]);
            memcpy(joined + used, state.path[index], length);
            used += length;
        }
        joined[used] = '\0';
    }
    fprintf(output, "PATH %d %d %d %d %s\n", state.totals[0], state.totals[1],
            state.totals[2], state.totals[3], joined);
}

static void handle_query(FILE *output, const Store *store, const Tokens *tokens) {
    if (tokens->count != 3) {
        fprintf(output, "ERR ARG_COUNT\n");
        return;
    }
    const char *stop_id = tokens->tokens[1];
    if (!valid_id(stop_id)) {
        fprintf(output, "ERR BAD_ID\n");
        return;
    }
    int bound = 0;
    if (!parse_integer(tokens->tokens[2], &bound)) {
        fprintf(output, "ERR BAD_INT\n");
        return;
    }
    if (!in_range(bound, 0, MAX_MINUTES)) {
        fprintf(output, "ERR RANGE\n");
        return;
    }
    if (!store_has_stop(store, stop_id)) {
        fprintf(output, "ERR NO_STOP\n");
        return;
    }
    Route rows[MAX_ROUTES];
    int count = query_departures(store, stop_id, bound, rows, MAX_ROUTES);
    if (count == 0) {
        fprintf(output, "NONE\n");
        return;
    }
    for (int index = 0; index < count; index += 1) {
        fprintf(output, "ROUTE %s %s %d %d %d\n", rows[index].id, rows[index].to,
                rows[index].minutes, rows[index].fare, rows[index].dist);
    }
}

static void handle_rank(FILE *output, const Store *store, const Tokens *tokens) {
    if (tokens->count != 3) {
        fprintf(output, "ERR ARG_COUNT\n");
        return;
    }
    int k = 0;
    if (!parse_integer(tokens->tokens[1], &k)) {
        fprintf(output, "ERR BAD_INT\n");
        return;
    }
    if (!in_range(k, 1, 100000)) {
        fprintf(output, "ERR RANGE\n");
        return;
    }
    int metric = metric_from_text(tokens->tokens[2]);
    if (metric < 0) {
        fprintf(output, "ERR BAD_METRIC\n");
        return;
    }
    char ids[MAX_STOPS][ID_LEN];
    int values[MAX_STOPS];
    int count = ranking_top_stops(store, k, metric, ids, values, MAX_STOPS);
    if (count == 0) {
        fprintf(output, "NONE\n");
        return;
    }
    for (int index = 0; index < count; index += 1) {
        fprintf(output, "RANK %s %d\n", ids[index], values[index]);
    }
}

static void handle_mutation(FILE *output, Store *store, History *history,
                            const Tokens *tokens, const char *command) {
    const char *code = NULL;
    if (strcmp(command, "STOP_ADD") == 0) {
        code = mutation_stop_add(store, history, tokens);
        if (code == NULL) {
            int index = store_find_stop(store, tokens->tokens[1]);
            fprintf(output, "OK STOP %s %d\n", tokens->tokens[1],
                    store->stops[index].zone);
        }
    } else if (strcmp(command, "ROUTE_ADD") == 0) {
        code = mutation_route_add(store, history, tokens);
        if (code == NULL) {
            fprintf(output, "OK ROUTE %s\n", tokens->tokens[1]);
        }
    } else if (strcmp(command, "ROUTE_UPD") == 0) {
        code = mutation_route_upd(store, history, tokens);
        if (code == NULL) {
            fprintf(output, "OK UPD %s\n", tokens->tokens[1]);
        }
    } else {
        code = mutation_route_del(store, history, tokens);
        if (code == NULL) {
            fprintf(output, "OK DEL %s\n", tokens->tokens[1]);
        }
    }
    if (code != NULL) {
        fprintf(output, "ERR %s\n", code);
    }
}

void dispatch_command(FILE *output, Store *store, History *history, const Tokens *tokens) {
    char command[TOKEN_LEN];
    upper_copy(tokens->tokens[0], command, sizeof(command));
    if (strcmp(command, "STOP_ADD") == 0 || strcmp(command, "ROUTE_ADD") == 0
        || strcmp(command, "ROUTE_UPD") == 0 || strcmp(command, "ROUTE_DEL") == 0) {
        handle_mutation(output, store, history, tokens, command);
        return;
    }
    if (strcmp(command, "PLAN") == 0) {
        handle_plan(output, store, tokens);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        handle_query(output, store, tokens);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        handle_rank(output, store, tokens);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (tokens->count != 1) {
            fprintf(output, "ERR ARG_COUNT\n");
            return;
        }
        const char *kind = history_undo(history, store);
        if (kind == NULL) {
            fprintf(output, "ERR NO_HISTORY\n");
        } else {
            fprintf(output, "OK UNDO %s\n", kind);
        }
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (tokens->count != 1) {
            fprintf(output, "ERR ARG_COUNT\n");
            return;
        }
        char report[512];
        analytics_summarize(store, report, sizeof(report));
        fprintf(output, "%s\n", report);
        return;
    }
    fprintf(output, "ERR UNKNOWN\n");
}

int run_stream(FILE *input, FILE *output) {
    Store store;
    History history;
    store.stop_count = 0;
    store.route_count = 0;
    history.count = 0;
    char line[1024];
    while (fgets(line, sizeof(line), input) != NULL) {
        Tokens tokens;
        if (!tokenize_line(line, &tokens)) {
            fprintf(output, "ERR ARG_COUNT\n");
            continue;
        }
        if (tokens.count == 0 || is_comment(&tokens)) {
            continue;
        }
        char command[TOKEN_LEN];
        upper_copy(tokens.tokens[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch_command(output, &store, &history, &tokens);
    }
    return 0;
}

int main(void) {
    return run_stream(stdin, stdout);
}
