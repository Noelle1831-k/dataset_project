#include "app.h"

void dispatch(GameState *state, int argc, char *tokens[], char *out, size_t cap) {
    if (argc < 1) {
        app_fail(out, "E_ARGS");
        return;
    }
    const char *command = tokens[0];
    int args_count = argc - 1;
    char **args = tokens + 1;
    if (strcmp(command, "INIT") == 0) {
        init_game(state, args_count, args, out, cap);
        return;
    }
    if (strcmp(command, "RECRUIT") == 0) {
        recruit(state, args_count, args, out, cap);
        return;
    }
    if (strcmp(command, "MOVE") == 0) {
        move_unit(state, args_count, args, out, cap);
        return;
    }
    if (strcmp(command, "ENGAGE") == 0) {
        engage(state, args_count, args, out, cap);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        long long count = 1;
        if (args_count > 1) {
            app_fail(out, "E_ARGS");
            return;
        }
        if (args_count == 1 && !parse_integer(args[0], 1, 100, &count)) {
            app_fail(out, "E_ARGS");
            return;
        }
        undo_state(state, (int)count, out, cap);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        run_query(state, args_count, args, out, cap);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        run_stats(state, args_count, args, out, cap);
        return;
    }
    if (strcmp(command, "TOP") == 0) {
        run_top(state, args_count, args, out, cap);
        return;
    }
    app_fail(out, "E_CMD");
}

int main(void) {
    GameState state;
    new_state(&state);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[12];
        int argc = tokenize_line(line, tokens, 12);
        if (argc == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (argc != 1) {
                printf("ERR E_ARGS\n");
                continue;
            }
            break;
        }
        char result[OUT_CAP];
        dispatch(&state, argc, tokens, result, sizeof(result));
        printf("%s\n", result);
    }
    return 0;
}
