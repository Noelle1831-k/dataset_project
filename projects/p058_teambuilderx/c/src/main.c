#include "app.h"

static State state;
static History history;

static void dispatch(int argc, char **argv) {
    char command[64];
    copy_text(command, sizeof(command), argv[0]);
    to_upper(command);
    int count = argc - 1;
    char **args = argv + 1;
    if (strcmp(command, "INIT") == 0) {
        cmd_init(&state, &history, count, args);
    } else if (strcmp(command, "SIGN") == 0) {
        cmd_sign(&state, &history, count, args);
    } else if (strcmp(command, "TRAIN") == 0) {
        cmd_train(&state, &history, count, args);
    } else if (strcmp(command, "RELEASE") == 0) {
        cmd_release(&state, &history, count, args);
    } else if (strcmp(command, "MATCH") == 0) {
        cmd_match(&state, &history, count, args);
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(&state, count, args);
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            print_error("SYNTAX");
        } else {
            cmd_undo(&state, &history, args[0]);
        }
    } else {
        print_error("SYNTAX");
    }
}

int main(void) {
    init_state(&state);
    init_history(&history);
    char line[512];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[64];
        copy_text(command, sizeof(command), tokens[0]);
        to_upper(command);
        if (strcmp(command, "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            print_error("SYNTAX");
            continue;
        }
        dispatch(count, tokens);
    }
    return 0;
}
