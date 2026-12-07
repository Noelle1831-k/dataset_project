#include "app.h"

static void dispatch(State *state, char tokens[][TOKEN_MAX], int count) {
    char name[NAME_MAX];
    command_name(tokens, count, name);
    if (strcmp(name, "DEFINE") == 0) {
        apply_define(state, tokens, count);
        return;
    }
    if (strcmp(name, "MOVE") == 0) {
        apply_move(state, tokens, count);
        return;
    }
    if (strcmp(name, "RESIZE") == 0) {
        apply_resize(state, tokens, count);
        return;
    }
    if (strcmp(name, "ALIGN") == 0) {
        apply_align(state, tokens, count);
        return;
    }
    if (strcmp(name, "SELECT") == 0) {
        apply_select(state, tokens, count);
        return;
    }
    if (strcmp(name, "TOP") == 0) {
        apply_top(state, tokens, count);
        return;
    }
    if (strcmp(name, "GRID") == 0) {
        apply_grid(state, tokens, count);
        return;
    }
    if (strcmp(name, "STATS") == 0) {
        apply_stats(state, tokens, count);
        return;
    }
    if (strcmp(name, "EXPORT") == 0) {
        apply_export(state, tokens, count);
        return;
    }
    if (strcmp(name, "UNDO") == 0) {
        char reverted[NAME_MAX];
        if (count != 1) {
            printf("ERR ARG\n");
            return;
        }
        if (!history_undo(state, reverted)) {
            printf("ERR EMPTY\n");
            return;
        }
        printf("OK UNDO %s\n", reverted);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    static State state;
    char line[8192];
    store_init(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[TOKEN_CAP][TOKEN_MAX];
        char name[NAME_MAX];
        int count = tokenize(line, tokens, TOKEN_CAP);
        if (count == 0) {
            continue;
        }
        command_name(tokens, count, name);
        if (strcmp(name, "QUIT") == 0 || strcmp(name, "EXIT") == 0) {
            break;
        }
        dispatch(&state, tokens, count);
    }
    return 0;
}
