#include "app.h"

static bool is_known(const char *command) {
    return strcmp(command, "INIT") == 0 || strcmp(command, "DIVE") == 0 ||
           strcmp(command, "SCAN") == 0 || strcmp(command, "COLLECT") == 0 ||
           strcmp(command, "UNDO") == 0 || strcmp(command, "QUERY") == 0 ||
           strcmp(command, "RANK") == 0 || strcmp(command, "STATS") == 0 ||
           strcmp(command, "QUIT") == 0;
}

static bool execute(State *state, char tokens[][MAX_TOKEN_LEN], int count) {
    const char *command = tokens[0];
    if (strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return true;
        }
        return false;
    }
    if (strcmp(command, "INIT") == 0) {
        if (count != 3) {
            printf("ERR ARG\n");
            return true;
        }
        int oxygen = 0;
        int capacity = 0;
        if (!parse_positive(tokens[1], 1000000, &oxygen) ||
            !parse_positive(tokens[2], 1000000, &capacity)) {
            printf("ERR ARG\n");
            return true;
        }
        init_command(state, oxygen, capacity);
        return true;
    }
    if (!is_known(command)) {
        printf("ERR CMD\n");
        return true;
    }
    if (!state->initialized) {
        printf("ERR NO_INIT\n");
        return true;
    }
    if (strcmp(command, "DIVE") == 0) {
        if (count != 2) {
            printf("ERR ARG\n");
        } else {
            dive_command(state, tokens[1]);
        }
    } else if (strcmp(command, "SCAN") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
        } else {
            scan_command(state);
        }
    } else if (strcmp(command, "COLLECT") == 0) {
        if (count != 2) {
            printf("ERR ARG\n");
        } else {
            collect_command(state, tokens[1]);
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
        } else {
            undo_command(state);
        }
    } else if (strcmp(command, "QUERY") == 0) {
        query_command(state, tokens, count);
    } else if (strcmp(command, "RANK") == 0) {
        int limit = 3;
        if (count > 2 || !parse_count(tokens, count, 1, 3, 100, &limit)) {
            printf("ERR ARG\n");
        } else {
            rank_command(state, limit);
        }
    } else if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
        } else {
            stats_command(state);
        }
    }
    return true;
}

int main(void) {
    State state;
    state.initialized = 0;
    char line[256];
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (!execute(&state, tokens, count)) {
            break;
        }
    }
    return 0;
}
