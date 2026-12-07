#include "app.h"
#include <ctype.h>

static void dispatch(State *state, int argc, char tokens[][TOKEN_LEN]) {
    const char *command = tokens[0];
    if (strcmp(command, "INIT") == 0) {
        int cash = 0;
        if (argc != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_int(tokens[1], 0, 1000000000, &cash)) {
            printf("ERR RANGE\n");
            return;
        }
        clear_history();
        state_init(state, cash);
        printf("OK INIT %d\n", cash);
        return;
    }
    if (strcmp(command, "HIRE") == 0) {
        printf("%s\n", cmd_hire(state, argc, tokens));
        return;
    }
    if (strcmp(command, "OPEN") == 0) {
        printf("%s\n", cmd_open(state, argc, tokens));
        return;
    }
    if (strcmp(command, "BOOK") == 0) {
        printf("%s\n", cmd_book(state, argc, tokens));
        return;
    }
    if (strcmp(command, "RUN") == 0) {
        printf("%s\n", cmd_run(state, argc, tokens));
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        char label[64];
        if (argc != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!undo(state, label, sizeof(label))) {
            printf("ERR NO_HISTORY\n");
            return;
        }
        printf("OK UNDO %s\n", label);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        handle_query(state, argc, tokens);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    State state;
    state_init(&state, 0);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, count, tokens);
    }
    return 0;
}
