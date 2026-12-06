#include "app.h"

int dispatch(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    if (strcmp(toks[0], "CANVAS") == 0) {
        return cmd_canvas(state, toks, n);
    }
    if (strcmp(toks[0], "DEF") == 0) {
        return cmd_def(state, toks, n);
    }
    if (strcmp(toks[0], "APPLY") == 0) {
        return cmd_apply(state, toks, n);
    }
    if (strcmp(toks[0], "DELETE") == 0) {
        return cmd_delete(state, toks, n);
    }
    if (strcmp(toks[0], "UNDO") == 0) {
        return cmd_undo(state, toks, n);
    }
    if (strcmp(toks[0], "QUERY") == 0) {
        return dispatch_query(state, toks, n);
    }
    if (strcmp(toks[0], "REPORT") == 0) {
        if (n < 2) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        if (strcmp(toks[1], "STATS") == 0) {
            return cmd_stats(state, toks, n);
        }
        if (strcmp(toks[1], "RANK") == 0) {
            return cmd_rank(state, toks, n);
        }
        printf("ERR SYNTAX\n");
        return 0;
    }
    printf("ERR SYNTAX\n");
    return 0;
}

int run(FILE *input) {
    char line[4096];
    State state;
    state_init(&state, 1000, 1000);
    while (fgets(line, sizeof(line), input) != NULL) {
        char toks[MAX_TOKENS][MAX_TOKEN_LEN];
        int n = tokenize_line(line, toks, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        if (strcmp(toks[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, toks, n);
    }
    return 0;
}

int main(void) {
    return run(stdin);
}
