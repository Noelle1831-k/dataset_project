#include "app.h"

static void dispatch(State *state, char *command, char **args, int count) {
    if (strcmp(command, "ADD") == 0) {
        mutation_add(state, args, count);
    } else if (strcmp(command, "SET") == 0) {
        mutation_set(state, args, count);
    } else if (strcmp(command, "DEL") == 0) {
        mutation_del(state, args, count);
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 0) {
            printf("ERR SYNTAX\n");
        } else {
            history_undo(state);
        }
    } else if (strcmp(command, "LIST") == 0) {
        query_list(state, args, count);
    } else if (strcmp(command, "TOP") == 0) {
        ranking_top(state, args, count);
    } else if (strcmp(command, "STATS") == 0) {
        analytics_stats(state, args, count);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    State state;
    store_init(&state);
    char line[8192];
    char *tokens[32];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int token_count = tokenize(line, tokens, 32);
        if (token_count == 0) {
            continue;
        }
        uppercase(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, tokens[0], tokens + 1, token_count - 1);
    }
    return 0;
}
