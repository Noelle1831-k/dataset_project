#include "app.h"

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[4096];
    char *tokens[TOKEN_LIMIT];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int token_count = split_line(line, tokens, TOKEN_LIMIT);
        if (token_count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (token_count == 1) {
                break;
            }
            printf("ERR ARG\n");
            continue;
        }
        char result[128];
        const char *message = NULL;
        if (strcmp(tokens[0], "ADD") == 0) {
            message = add_item(&store, &history, &tokens[1], token_count - 1,
                               result, sizeof(result));
        } else if (strcmp(tokens[0], "EDIT") == 0) {
            message = edit_item(&store, &history, &tokens[1], token_count - 1,
                                result, sizeof(result));
        } else if (strcmp(tokens[0], "DEL") == 0) {
            message = delete_item(&store, &history, &tokens[1], token_count - 1,
                                  result, sizeof(result));
        } else if (strcmp(tokens[0], "SEARCH") == 0) {
            run_search(&store, &tokens[1], token_count - 1);
        } else if (strcmp(tokens[0], "RANK") == 0) {
            run_rank(&store, &tokens[1], token_count - 1);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            run_stats(&store, &tokens[1], token_count - 1);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            if (token_count != 1) {
                message = "ERR ARG";
            } else {
                char action[MAX_ACTION];
                if (history_undo(&history, &store, action, sizeof(action))) {
                    snprintf(result, sizeof(result), "OK UNDO %s", action);
                    message = result;
                } else {
                    message = "ERR UNDO";
                }
            }
        } else {
            message = "ERR CMD";
        }
        if (message != NULL) {
            printf("%s\n", message);
        }
    }
    history_clear(&history);
    return 0;
}
