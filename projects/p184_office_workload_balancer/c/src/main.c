#include "app.h"

void dispatch(Store *state, char tokens[][TOKEN_SIZE], int count, Response *response) {
    if (count == 0) {
        return;
    }
    upper_ascii(tokens[0]);
    char *command = tokens[0];
    char (*args)[TOKEN_SIZE] = tokens + 1;
    int arg_count = count - 1;
    if (strcmp(command, "ADD") == 0) {
        cmd_add(state, args, arg_count, response);
    } else if (strcmp(command, "TASK") == 0) {
        cmd_task(state, args, arg_count, response);
    } else if (strcmp(command, "SET") == 0) {
        cmd_set(state, args, arg_count, response);
    } else if (strcmp(command, "AUTO") == 0) {
        cmd_auto(state, args, arg_count, response);
    } else if (strcmp(command, "DONE") == 0) {
        cmd_done(state, args, arg_count, response);
    } else if (strcmp(command, "DELETE") == 0) {
        cmd_delete(state, args, arg_count, response);
    } else if (strcmp(command, "LIST") == 0) {
        cmd_list(state, args, arg_count, response);
    } else if (strcmp(command, "TOP") == 0) {
        cmd_top(state, args, arg_count, response);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(state, args, arg_count, response);
    } else if (strcmp(command, "UNDO") == 0) {
        if (arg_count != 0) {
            response_error(response, "SYNTAX");
        } else {
            undo_last(state, response);
        }
    } else {
        response_error(response, "UNKNOWN");
    }
}

int run_stream(void) {
    Store *state = (Store *)malloc(sizeof(Store));
    Response *response = (Response *)malloc(sizeof(Response));
    if (state == NULL || response == NULL) {
        free(state);
        free(response);
        return 1;
    }
    init_store(state);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_ARGS][TOKEN_SIZE];
        int count = split_line(line, tokens, MAX_ARGS);
        if (count == 0) {
            continue;
        }
        upper_ascii(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        response_clear(response);
        dispatch(state, tokens, count, response);
        for (int i = 0; i < response->count; i++) {
            printf("%s\n", response->lines[i]);
        }
    }
    free(response);
    free(state);
    return 0;
}

int main(void) {
    return run_stream();
}
