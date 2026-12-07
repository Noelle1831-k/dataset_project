#include "app.h"

int main(void) {
    State state;
    memset(&state, 0, sizeof(state));
    char line[4096];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        int command = command_of(tokens[0]);
        if (command == 0) {
            printf("ERR CMD\n");
            continue;
        }
        if (command == CMD_QUIT) {
            break;
        }
        if (command == CMD_INIT) {
            if (!arity(count, 2)) {
                printf("ERR SYNTAX\n");
                continue;
            }
            long long capital = 0;
            if (!parse_int(tokens[1], 0, 1000000000, &capital)) {
                printf("ERR ARG\n");
                continue;
            }
            history_reset();
            state_reset(&state, capital);
            printf("OK INIT %lld\n", capital);
            continue;
        }
        if (!state.initialized) {
            printf("ERR NOINIT\n");
            continue;
        }
        if (command == CMD_BUILD) {
            cmd_build(&state, tokens, count);
        } else if (command == CMD_GUEST) {
            cmd_guest(&state, tokens, count);
        } else if (command == CMD_STEP) {
            cmd_step(&state, tokens, count);
        } else if (command == CMD_UNDO) {
            cmd_undo(&state, tokens, count);
        } else if (command == CMD_REPORT) {
            cmd_report(&state, tokens, count);
        } else if (command == CMD_RANK) {
            cmd_rank(&state, tokens, count);
        }
    }
    return 0;
}
