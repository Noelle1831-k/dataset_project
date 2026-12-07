#include "app.h"

static void dispatch(State *state, const Command *command) {
    if (strcmp(command->name, "INIT") == 0) {
        cmd_init(state, command);
    } else if (strcmp(command->name, "OFFER") == 0) {
        cmd_offer(state, command);
    } else if (strcmp(command->name, "PLACE") == 0) {
        cmd_place(state, command);
    } else if (strcmp(command->name, "UNDO") == 0) {
        cmd_undo(state, command);
    } else if (strcmp(command->name, "STATE") == 0) {
        cmd_state(state, command);
    } else if (strcmp(command->name, "CELL") == 0) {
        cmd_cell(state, command);
    } else if (strcmp(command->name, "SCORES") == 0) {
        cmd_scores(state, command);
    } else if (strcmp(command->name, "STATS") == 0) {
        cmd_stats(state, command);
    } else {
        printf("ERR BAD_CMD\n");
    }
}

static int run_stream(State *state) {
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command command = read_command(line);
        if (command.empty) {
            continue;
        }
        if (strcmp(command.name, "QUIT") == 0) {
            break;
        }
        dispatch(state, &command);
    }
    return 0;
}

int main(void) {
    State state;
    new_state(&state);
    return run_stream(&state);
}
