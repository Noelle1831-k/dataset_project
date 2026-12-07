#include "app.h"

int main(void) {
    Store state;
    store_init(&state);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        const char *error = NULL;
        if (strcmp(tokens[0], "ADD") == 0) {
            error = command_add(&state, tokens, count);
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            error = command_update(&state, tokens, count);
        } else if (strcmp(tokens[0], "DELETE") == 0) {
            error = command_delete(&state, tokens, count);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            if (count != 1) {
                error = "ARG_COUNT";
            } else if (history_depth(&state) == 0) {
                error = "NO_HISTORY";
            } else {
                const char *kind = undo_command(&state);
                printf("OK UNDO %s\n", kind);
            }
        } else if (strcmp(tokens[0], "LIST") == 0) {
            if (count != 2 && count != 3) {
                error = "ARG_COUNT";
            } else if (strcmp(tokens[1], "ALL") != 0 && !valid_type(tokens[1])) {
                error = "TYPE";
            } else {
                int max_dist = 0;
                int has_max = 0;
                if (count == 3) {
                    has_max = 1;
                    if (!parse_range(tokens[2], 0, 100000, &max_dist)) {
                        error = "VALUE";
                    }
                }
                if (error == NULL) {
                    print_list(&state, tokens[1], max_dist, has_max);
                }
            }
        } else if (strcmp(tokens[0], "TOP") == 0) {
            if (count != 3) {
                error = "ARG_COUNT";
            } else if (!rank_field(tokens[1])) {
                error = "FIELD";
            } else {
                int limit = 0;
                if (!parse_range(tokens[2], 1, 100, &limit)) {
                    error = "VALUE";
                } else {
                    print_top(&state, tokens[1], limit);
                }
            }
        } else if (strcmp(tokens[0], "ROUTE") == 0) {
            if (count != 3) {
                error = "ARG_COUNT";
            } else if (!valid_id(tokens[1])) {
                error = "ID";
            } else if (find_body(&state, tokens[1]) < 0) {
                error = "NOT_FOUND";
            } else {
                int budget = 0;
                if (!parse_range(tokens[2], 0, 1000000, &budget)) {
                    error = "VALUE";
                } else {
                    print_route(&state, tokens[1], budget);
                }
            }
        } else if (strcmp(tokens[0], "STATS") == 0) {
            if (count != 1) {
                error = "ARG_COUNT";
            } else {
                print_stats(&state);
            }
        } else {
            error = "UNKNOWN_CMD";
        }
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
    }
    return 0;
}
