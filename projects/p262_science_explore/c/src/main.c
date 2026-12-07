#include "app.h"

void dispatch(Store *store, int token_count, char **tokens, char *out, size_t cap) {
    const char *command = tokens[0];
    int argc = token_count - 1;
    char **argv = &tokens[1];
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, argc, argv, out, cap);
    } else if (strcmp(command, "SET") == 0) {
        cmd_update(store, argc, argv, out, cap);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_delete(store, argc, argv, out, cap);
    } else if (strcmp(command, "RUN") == 0) {
        cmd_run(store, argc, argv, out, cap);
    } else if (strcmp(command, "UNDO") == 0) {
        if (argc != 0) {
            out_append(out, cap, "ERR ARG");
        } else {
            undo_last(store, out, cap);
        }
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(store, argc, argv, out, cap);
    } else if (strcmp(command, "RANK") == 0) {
        cmd_rank(store, argc, argv, out, cap);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, argc, argv, out, cap);
    } else {
        out_append(out, cap, "ERR CMD");
    }
}

int main(void) {
    Store store;
    memset(&store, 0, sizeof(Store));
    char line[MAX_LINE];
    char response[OUT_SIZE];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 && count == 1) {
            break;
        }
        response[0] = '\0';
        dispatch(&store, count, tokens, response, sizeof(response));
        if (response[0] != '\0') {
            printf("%s\n", response);
        }
    }
    return 0;
}
