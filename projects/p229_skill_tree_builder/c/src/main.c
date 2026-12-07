#include "app.h"

static const char *add_command(Store *state, char *tokens[], int count) {
    int node_id;
    int cost;
    int power;
    int prereq;
    if (count != 7) {
        return "ARGS";
    }
    if (!parser_range(tokens[2], 1, 1000000000, &node_id)) {
        return "ARGS";
    }
    if (!parser_range(tokens[4], 0, 1000000, &cost)) {
        return "ARGS";
    }
    if (!parser_range(tokens[5], 0, 1000000, &power)) {
        return "ARGS";
    }
    if (!parser_range(tokens[6], 0, 1000000000, &prereq)) {
        return "ARGS";
    }
    if (!parser_valid_name(tokens[3])) {
        return "ARGS";
    }
    const char *error = mutations_add(state, node_id, tokens[3], cost, power,
                                      prereq);
    if (error != NULL) {
        return error;
    }
    printf("OK ADD %d\n", node_id);
    return NULL;
}

static const char *node_command(Store *state, char *tokens[], int count) {
    if (count < 2) {
        return "ARGS";
    }
    if (strcmp(tokens[1], "ADD") == 0) {
        return add_command(state, tokens, count);
    }
    if (strcmp(tokens[1], "UPDATE") == 0) {
        int node_id;
        int cost;
        int power;
        if (count != 5) {
            return "ARGS";
        }
        if (!parser_range(tokens[2], 1, 1000000000, &node_id)) {
            return "ARGS";
        }
        if (!parser_range(tokens[3], 0, 1000000, &cost)) {
            return "ARGS";
        }
        if (!parser_range(tokens[4], 0, 1000000, &power)) {
            return "ARGS";
        }
        const char *error = mutations_update(state, node_id, cost, power);
        if (error != NULL) {
            return error;
        }
        printf("OK UPDATE %d\n", node_id);
        return NULL;
    }
    if (strcmp(tokens[1], "REMOVE") == 0) {
        int node_id;
        if (count != 3) {
            return "ARGS";
        }
        if (!parser_range(tokens[2], 1, 1000000000, &node_id)) {
            return "ARGS";
        }
        const char *error = mutations_remove(state, node_id);
        if (error != NULL) {
            return error;
        }
        printf("OK REMOVE %d\n", node_id);
        return NULL;
    }
    return "CMD";
}

static const char *process(Store *state, char *tokens[], int count,
                           int *should_stop) {
    const char *command;
    *should_stop = 0;
    if (count == 0) {
        return NULL;
    }
    command = tokens[0];
    if (strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            return "ARGS";
        }
        *should_stop = 1;
        return NULL;
    }
    if (strcmp(command, "INIT") == 0) {
        int points;
        if (state->initialized) {
            return "STATE";
        }
        if (count != 3) {
            return "ARGS";
        }
        if (!parser_range(tokens[2], 0, 1000000000, &points)) {
            return "ARGS";
        }
        if (!parser_valid_name(tokens[1])) {
            return "ARGS";
        }
        store_reset(state, tokens[1], points);
        printf("OK INIT %s %d\n", tokens[1], points);
        return NULL;
    }
    if (!state->initialized) {
        return "NO_INIT";
    }
    if (strcmp(command, "NODE") == 0) {
        return node_command(state, tokens, count);
    }
    if (strcmp(command, "LEARN") == 0) {
        int node_id;
        if (count != 2) {
            return "ARGS";
        }
        if (!parser_range(tokens[1], 1, 1000000000, &node_id)) {
            return "ARGS";
        }
        const char *error = mutations_learn(state, node_id);
        if (error != NULL) {
            return error;
        }
        printf("OK LEARN %d %d\n", node_id, store_remaining_points(state));
        return NULL;
    }
    if (strcmp(command, "UNDO") == 0) {
        char kind[12];
        int node_id = 0;
        if (count != 1) {
            return "ARGS";
        }
        if (!history_undo(state, kind, &node_id)) {
            return "HISTORY";
        }
        printf("OK UNDO %s %d\n", kind, node_id);
        return NULL;
    }
    if (strcmp(command, "QUERY") == 0) {
        int result = query_execute(state, &tokens[1], count - 1);
        if (result == 1) {
            return "ARGS";
        }
        if (result == 2) {
            return "MODE";
        }
        return NULL;
    }
    if (strcmp(command, "STATS") == 0) {
        char report[256];
        if (count != 1) {
            return "ARGS";
        }
        analytics_report(state, report, sizeof(report));
        printf("%s\n", report);
        return NULL;
    }
    return "CMD";
}

int main(void) {
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = parser_split(line, tokens, MAX_TOKENS);
        int should_stop = 0;
        const char *error = process(&g_store, tokens, count, &should_stop);
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
        if (should_stop) {
            break;
        }
    }
    return 0;
}
