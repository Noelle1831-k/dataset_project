#include "app.h"

static void print_undo(int kind) {
    if (kind == UNDO_USER) {
        printf("UNDO USER\n");
    } else if (kind == UNDO_EXERCISE) {
        printf("UNDO EXERCISE\n");
    } else if (kind == UNDO_LOG) {
        printf("UNDO LOG\n");
    } else if (kind == UNDO_GOAL) {
        printf("UNDO GOAL\n");
    }
}

void dispatch(State *st, UndoStack *stack, const char *cmd, int argc, char **argv) {
    if (cmd_is(cmd, "USER")) {
        cmd_user(st, stack, argc, argv);
        return;
    }
    if (cmd_is(cmd, "EXERCISE")) {
        cmd_exercise(st, stack, argc, argv);
        return;
    }
    if (cmd_is(cmd, "LOG")) {
        cmd_log(st, stack, argc, argv);
        return;
    }
    if (cmd_is(cmd, "GOAL")) {
        cmd_goal(st, stack, argc, argv);
        return;
    }
    if (cmd_is(cmd, "QUERY")) {
        query_command(st, argc, argv);
        return;
    }
    if (cmd_is(cmd, "RANK")) {
        rank_command(st, argc, argv);
        return;
    }
    if (cmd_is(cmd, "UNDO")) {
        int kind = undo_last(st, stack);
        if (kind == UNDO_NONE) {
            printf("ERR EMPTY\n");
        } else {
            print_undo(kind);
        }
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    State st;
    init_state(&st);
    UndoStack stack;
    memset(&stack, 0, sizeof(UndoStack));
    char line[MAX_LINE];
    while (fgets(line, MAX_LINE, stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int n = tokenize_line(line, tokens, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        if (cmd_is(tokens[0], "QUIT")) {
            break;
        }
        char *argv[MAX_TOKENS];
        for (int i = 0; i < n; i++) {
            argv[i] = tokens[i];
        }
        dispatch(&st, &stack, argv[0], n - 1, &argv[1]);
    }
    return 0;
}
