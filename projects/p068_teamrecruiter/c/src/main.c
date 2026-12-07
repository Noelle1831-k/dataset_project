#include "app.h"

static void dispatch(State *state, int argc, char **argv) {
    if (strcmp(argv[0], "INIT") == 0) {
        handle_init(state, argc, argv);
    } else if (strcmp(argv[0], "ADD") == 0) {
        handle_add(state, argc, argv);
    } else if (strcmp(argv[0], "SIGN") == 0) {
        handle_sign(state, argc, argv);
    } else if (strcmp(argv[0], "RELEASE") == 0) {
        handle_release(state, argc, argv);
    } else if (strcmp(argv[0], "TRAIN") == 0) {
        handle_train(state, argc, argv);
    } else if (strcmp(argv[0], "UNDO") == 0) {
        handle_undo(state, argc, argv);
    } else if (strcmp(argv[0], "QUERY") == 0) {
        handle_query(state, argc, argv);
    } else if (strcmp(argv[0], "RANK") == 0) {
        handle_rank(state, argc, argv);
    } else if (strcmp(argv[0], "STATS") == 0) {
        handle_stats(state, argc, argv);
    } else {
        print_error("UNKNOWN_CMD");
    }
}

int main(void) {
    State state;
    char line[8192];
    char *tokens[MAX_ARGS];
    int argc;
    memset(&state, 0, sizeof(state));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        argc = split_line(line, tokens, MAX_ARGS);
        if (argc == 0) {
            continue;
        }
        uppercase_token(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        dispatch(&state, argc, tokens);
    }
    return 0;
}
