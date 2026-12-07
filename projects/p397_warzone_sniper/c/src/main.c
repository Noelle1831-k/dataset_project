#include "app.h"

int main(void) {
    State state;
    History history;
    init_state(&state);
    history_clear(&history);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int argc = tokenize(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        uppercase_word(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(tokens[0], "INIT") == 0) {
            command_init(argc, tokens, &state, &history);
        } else if (strcmp(tokens[0], "ADD") == 0) {
            command_add(argc, tokens, &state, &history);
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            command_update(argc, tokens, &state, &history);
        } else if (strcmp(tokens[0], "SHOT") == 0) {
            command_shot(argc, tokens, &state, &history);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            if (argc != 2) {
                printf("ERR ARGS\n");
            } else {
                int steps = 0;
                if (!parse_integer(tokens[1], &steps)) {
                    printf("ERR ARGS\n");
                } else if (steps < 1) {
                    printf("ERR RANGE\n");
                } else if (!history_restore(&history, &state, steps)) {
                    printf("ERR HISTORY\n");
                } else {
                    printf("OK UNDO %d score=%d ammo=%d alert=%d failed=%d\n",
                           steps, state.score, state.ammo, state.alert,
                           state.failed);
                }
            }
        } else if (strcmp(tokens[0], "QUERY") == 0) {
            command_query(argc, tokens, &state);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            command_stats(argc, tokens, &state);
        } else {
            printf("ERR CMD\n");
        }
    }
    return 0;
}
