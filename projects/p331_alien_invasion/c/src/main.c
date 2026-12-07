#include "app.h"

static bool is_mutating(const char *command) {
    if (strcmp(command, "DEPLOY") == 0 || strcmp(command, "FIRE") == 0) {
        return true;
    }
    return strcmp(command, "ADVANCE") == 0;
}

static bool dispatch(Game *game, UndoStack *stack, char *line,
                     char *out, size_t out_size) {
    out[0] = '\0';
    char tokens[TOKEN_COUNT][TOKEN_SIZE];
    int count = split_line(line, tokens, TOKEN_COUNT);
    if (count == 0) {
        return true;
    }
    char command[32];
    uppercase_copy(tokens[0], command, sizeof(command));
    if (strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            snprintf(out, out_size, "ERR ARG");
            return true;
        }
        return false;
    }
    if (strcmp(command, "INIT") == 0) {
        bool ok = initialize_cmd(game, tokens, count, out, out_size);
        if (ok) {
            stack_clear(stack);
        }
        return true;
    }
    if (!game->initialized) {
        snprintf(out, out_size, "ERR NOINIT");
        return true;
    }
    if (is_mutating(command)) {
        Snapshot before;
        stack_capture(game, &before);
        bool ok = false;
        if (strcmp(command, "DEPLOY") == 0) {
            ok = deploy_cmd(game, tokens, count, out, out_size);
        } else if (strcmp(command, "FIRE") == 0) {
            ok = fire_cmd(game, tokens, count, out, out_size);
        } else {
            ok = advance_cmd(game, tokens, count, out, out_size);
        }
        if (ok) {
            stack_push(stack, &before);
        }
        return true;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            snprintf(out, out_size, "ERR ARG");
        } else {
            undo_cmd(stack, game, out, out_size);
        }
        return true;
    }
    if (strcmp(command, "QUERY") == 0) {
        query_cmd(game, tokens, count, out, out_size);
        return true;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            snprintf(out, out_size, "ERR ARG");
        } else {
            build_stats(game, out, out_size);
        }
        return true;
    }
    snprintf(out, out_size, "ERR CMD");
    return true;
}

int main(void) {
    Game game;
    game_default(&game);
    UndoStack stack;
    stack_init(&stack);
    char line[2048];
    char output[OUTPUT_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        bool keep_going = dispatch(&game, &stack, line, output, sizeof(output));
        if (!keep_going) {
            break;
        }
        if (output[0] != '\0') {
            printf("%s\n", output);
        }
    }
    return 0;
}
