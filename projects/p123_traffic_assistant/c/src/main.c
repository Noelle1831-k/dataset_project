#include "app.h"

static void dispatch(State *state, const char *command, int argc, char **args, Output *out) {
    if (strcmp(command, "ROAD") == 0) {
        command_road(state, argc, args, out);
    } else if (strcmp(command, "FLOW") == 0) {
        command_flow(state, argc, args, out);
    } else if (strcmp(command, "ACCIDENT") == 0) {
        command_accident(state, argc, args, out);
    } else if (strcmp(command, "QUALITY") == 0) {
        command_quality(state, argc, args, out);
    } else if (strcmp(command, "DEL") == 0) {
        command_del(state, argc, args, out);
    } else if (strcmp(command, "ROUTE") == 0) {
        command_route(state, argc, args, out);
    } else if (strcmp(command, "TOP") == 0) {
        command_top(state, argc, args, out);
    } else if (strcmp(command, "LIST") == 0) {
        command_list(state, argc, args, out);
    } else if (strcmp(command, "STATS") == 0) {
        command_stats(state, argc, args, out);
    } else if (strcmp(command, "UNDO") == 0) {
        command_undo(state, argc, args, out);
    } else {
        output_add(out, "ERR CMD");
    }
}

int main(void) {
    char line[1024];
    char command[16];
    char *args[MAX_ARGS];
    int argc = 0;
    int index;
    State state;
    Output out;
    state_init(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!parse_command(line, command, args, &argc)) {
            continue;
        }
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        output_clear(&out);
        dispatch(&state, command, argc, args, &out);
        for (index = 0; index < out.count; index += 1) {
            printf("%s\n", out.lines[index]);
        }
    }
    return 0;
}
