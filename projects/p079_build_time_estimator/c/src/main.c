#include "app.h"

static void dispatch(Store *store, History *history, char *tokens[], int count,
                     char *out, int cap) {
    if (strcmp(tokens[0], "ADD") == 0) {
        cmd_add(store, history, &tokens[1], count - 1, out, cap);
    } else if (strcmp(tokens[0], "SET") == 0) {
        cmd_set(store, history, &tokens[1], count - 1, out, cap);
    } else if (strcmp(tokens[0], "DEL") == 0) {
        cmd_del(store, history, &tokens[1], count - 1, out, cap);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        cmd_undo(store, history, &tokens[1], count - 1, out, cap);
    } else if (strcmp(tokens[0], "EST") == 0) {
        cmd_est(store, &tokens[1], count - 1, out, cap);
    } else if (strcmp(tokens[0], "RANK") == 0) {
        cmd_rank(store, &tokens[1], count - 1, out, cap);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        cmd_stats(store, &tokens[1], count - 1, out, cap);
    } else {
        snprintf(out, (size_t)cap, "ERR COMMAND");
    }
}

int main(void) {
    Store store;
    History history;
    char line[4096];
    char *tokens[MAX_TOKENS];
    char output[OUTPUT_SIZE];
    init_store(&store);
    init_history(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count, output, OUTPUT_SIZE);
        if (output[0] != '\0') {
            printf("%s\n", output);
        }
    }
    return 0;
}
