#include "app.h"

App app;

void cmd_init(App *state, char *tokens[], int count) {
    if (count != 5) {
        emit_err("BAD_ARGS");
        return;
    }
    int values[4];
    for (int i = 0; i < 4; i += 1) {
        if (!parse_int(tokens[i + 1], &values[i])) {
            emit_err("BAD_INT");
            return;
        }
    }
    int width = values[0];
    int height = values[1];
    int hero_hp = values[2];
    int hero_atk = values[3];
    if (!in_range(width, 1, 50) || !in_range(height, 1, 50)) {
        emit_err("BAD_VALUE");
        return;
    }
    if (!in_range(hero_hp, 1, 10000) || !in_range(hero_atk, 1, 1000)) {
        emit_err("BAD_VALUE");
        return;
    }
    reset_game(&state->game, width, height, hero_hp, hero_atk);
    state->history_count = 0;
    printf("OK INIT %d %d %d %d\n", width, height, hero_hp, hero_atk);
}

static void dispatch(App *state, char *tokens[], int count) {
    if (count == 0) {
        return;
    }
    const char *command = tokens[0];
    if (strcmp(command, "INIT") == 0) {
        cmd_init(state, tokens, count);
    } else if (strcmp(command, "ADD") == 0) {
        cmd_add(state, tokens, count);
    } else if (strcmp(command, "MOVE") == 0) {
        cmd_move(state, tokens, count);
    } else if (strcmp(command, "ATTACK") == 0) {
        cmd_attack(state, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(state, tokens, count);
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(&state->game, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            emit_err("BAD_ARGS");
        } else {
            cmd_stats(&state->game);
        }
    } else {
        emit_err("UNKNOWN_CMD");
    }
}

int main(void) {
    char line[8192];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count > 0 && strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&app, tokens, count);
    }
    return 0;
}
