#include "app.h"

void cmd_undo(GameState *state, History *hist, const Command *cmd) {
    int count = 1;
    if (cmd->argc - 1 > 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (cmd->argc - 1 == 1) {
        int value = 0;
        if (!parse_integer(arg_at(cmd, 0), &value)) {
            printf("ERR INT\n");
            return;
        }
        if (value < 1 || value > MAX_HISTORY) {
            printf("ERR RANGE\n");
            return;
        }
        count = value;
    }
    int applied = rollback(hist, state, count);
    if (applied == 0) {
        printf("ERR NOTHING_TO_UNDO\n");
        return;
    }
    printf("UNDO %d left=%d\n", applied, hist->count);
}

void dispatch(GameState *state, History *hist, const Command *cmd) {
    const char *name = cmd->argv[0];
    if (strcmp(name, "INIT") == 0) {
        cmd_init(state, cmd);
    } else if (strcmp(name, "SPAWN") == 0) {
        cmd_spawn(state, hist, cmd);
    } else if (strcmp(name, "MOVE") == 0) {
        cmd_move(state, hist, cmd);
    } else if (strcmp(name, "FIGHT") == 0) {
        cmd_fight(state, hist, cmd);
    } else if (strcmp(name, "USE") == 0) {
        cmd_use(state, hist, cmd);
    } else if (strcmp(name, "UNDO") == 0) {
        cmd_undo(state, hist, cmd);
    } else if (strcmp(name, "RANK") == 0) {
        cmd_rank(state, cmd);
    } else if (strcmp(name, "STATS") == 0) {
        cmd_stats(state, cmd);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
}

int main(void) {
    GameState state;
    History hist;
    char line[1024];
    init_state(&state);
    hist.count = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command cmd;
        split_tokens(line, &cmd);
        if (!parse_command(&cmd)) {
            continue;
        }
        if (strcmp(cmd.argv[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(cmd.argv[0], "INIT") != 0 && !state.inited) {
            printf("ERR NOT_INIT\n");
            continue;
        }
        dispatch(&state, &hist, &cmd);
    }
    return 0;
}
