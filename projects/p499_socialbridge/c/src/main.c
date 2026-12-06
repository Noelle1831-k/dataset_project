#include "app.h"

static void route_profile(State *state, History *history, char **tokens,
                          int count) {
    if (count < 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(tokens[1], "ADD") == 0) {
        cmd_add_profile(state, history, tokens + 2, count - 2);
    } else if (strcmp(tokens[1], "UPDATE") == 0) {
        cmd_update_profile(state, history, tokens + 2, count - 2);
    } else if (strcmp(tokens[1], "DEL") == 0) {
        cmd_delete_profile(state, history, tokens + 2, count - 2);
    } else {
        printf("ERR ARGS\n");
    }
}

static void route_request(State *state, History *history, char **tokens,
                          int count) {
    if (count < 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(tokens[1], "NEW") == 0) {
        cmd_new_request(state, history, tokens + 2, count - 2);
    } else if (strcmp(tokens[1], "RESPOND") == 0) {
        cmd_respond_request(state, history, tokens + 2, count - 2);
    } else {
        printf("ERR ARGS\n");
    }
}

void dispatch(State *state, History *history, char **tokens, int count) {
    if (strcmp(tokens[0], "PROFILE") == 0) {
        route_profile(state, history, tokens, count);
    } else if (strcmp(tokens[0], "REQUEST") == 0) {
        route_request(state, history, tokens, count);
    } else if (strcmp(tokens[0], "MSG") == 0) {
        if (count < 2) {
            printf("ERR ARGS\n");
        } else if (strcmp(tokens[1], "SEND") == 0) {
            cmd_send_message(state, history, tokens + 2, count - 2);
        } else if (strcmp(tokens[1], "INBOX") == 0) {
            run_inbox(state, tokens + 2, count - 2);
        } else {
            printf("ERR ARGS\n");
        }
    } else if (strcmp(tokens[0], "SEARCH") == 0) {
        run_search(state, tokens + 1, count - 1);
    } else if (strcmp(tokens[0], "RANK") == 0) {
        run_rank(state, tokens + 1, count - 1);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        run_stats(state, tokens + 1, count - 1);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        int amount = 0;
        int actual = 0;
        if (count != 2 || !in_range(tokens[1], 1, 999, &amount)) {
            printf("ERR ARGS\n");
        } else {
            actual = undo_history(state, history, amount);
            printf("OK UNDO %d\n", actual);
        }
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    static State state;
    static History history;
    char line[1024];
    char *tokens[MAX_TOKENS];
    init_state(&state);
    init_history(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *trimmed = trim_line(line);
        int count = 0;
        if (strcmp(trimmed, "EOF") == 0 || strcmp(trimmed, "QUIT") == 0) {
            break;
        }
        count = split_line(trimmed, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        dispatch(&state, &history, tokens, count);
    }
    return 0;
}
