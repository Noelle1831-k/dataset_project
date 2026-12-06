#include "app.h"

void dispatch(GameState *state, char tokens[][TOKEN_LEN], int count, const char *name) {
    if (strcmp(name, "INIT") == 0) {
        cmd_init(state, tokens, count);
    } else if (strcmp(name, "SEED") == 0) {
        cmd_seed(state, tokens, count);
    } else if (strcmp(name, "ADD") == 0) {
        cmd_add(state, tokens, count);
    } else if (strcmp(name, "MOVE") == 0) {
        cmd_move(state, tokens, count);
    } else if (strcmp(name, "ACT") == 0) {
        cmd_act(state, tokens, count);
    } else if (strcmp(name, "UNDO") == 0) {
        cmd_undo(state, tokens, count);
    } else if (strcmp(name, "QUERY") == 0) {
        cmd_query(state, tokens, count);
    } else if (strcmp(name, "CELLS") == 0) {
        cmd_cells(state, tokens, count);
    } else if (strcmp(name, "EVAL") == 0) {
        cmd_eval(state, tokens, count);
    } else if (strcmp(name, "RANK") == 0) {
        cmd_rank(state, tokens, count);
    } else if (strcmp(name, "STATS") == 0) {
        cmd_stats(state, tokens, count);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    GameState state;
    new_state(&state);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char name[TOKEN_LEN];
        command_of(tokens, count, name);
        if (strcmp(name, "QUIT") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
            }
            break;
        }
        dispatch(&state, tokens, count, name);
    }
    free_state(&state);
    return 0;
}
