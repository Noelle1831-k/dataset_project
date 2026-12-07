#include "app.h"

static void dispatch(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap) {
    if (strcmp(command->command, "INIT") == 0) {
        cmd_init(state, history, command, out, cap);
        return;
    }
    if (!state->initialized) {
        snprintf(out, cap, "ERR NO_INIT");
        return;
    }
    if (strcmp(command->command, "NAME") == 0) {
        cmd_name(state, history, command, out, cap);
        return;
    }
    if (strcmp(command->command, "TICK") == 0) {
        cmd_tick(state, history, command, out, cap);
        return;
    }
    if (strcmp(command->command, "PAUSE") == 0) {
        cmd_pause(state, history, command, out, cap);
        return;
    }
    if (strcmp(command->command, "RESUME") == 0) {
        cmd_resume(state, history, command, out, cap);
        return;
    }
    if (strcmp(command->command, "NEXT") == 0) {
        cmd_next(state, history, command, out, cap);
        return;
    }
    if (strcmp(command->command, "UNDO") == 0) {
        cmd_undo(state, history, command, out, cap);
        return;
    }
    if (strcmp(command->command, "STATUS") == 0) {
        if (command->argc != 0) {
            snprintf(out, cap, "ERR ARGS");
        } else {
            cmd_status(state, history, out, cap);
        }
        return;
    }
    if (strcmp(command->command, "RANK") == 0) {
        if (command->argc != 0) {
            snprintf(out, cap, "ERR ARGS");
        } else {
            cmd_rank(state, out, cap);
        }
        return;
    }
    if (strcmp(command->command, "STATS") == 0) {
        if (command->argc != 0) {
            snprintf(out, cap, "ERR ARGS");
        } else {
            cmd_stats(state, out, cap);
        }
        return;
    }
    snprintf(out, cap, "ERR UNKNOWN");
}

int main(void) {
    GameState state;
    History history;
    game_state_init(&state);
    history_clear(&history);
    char line[256];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedCommand command;
        if (!parse_command(line, &command)) {
            continue;
        }
        if (strcmp(command.command, "QUIT") == 0) {
            break;
        }
        char out[512];
        out[0] = '\0';
        dispatch(&state, &history, &command, out, sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
