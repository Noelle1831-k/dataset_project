#include "app.h"

void action_label(char *buffer, size_t cap, const char *command,
                  const ParsedCommand *parsed) {
    snprintf(buffer, cap, "%s", command);
    for (int i = 0; i < parsed->argc; i += 1) {
        size_t used = strlen(buffer);
        snprintf(buffer + used, cap - used, " %s", parsed->args[i]);
    }
}

static void print_result(const Result *result) {
    if (result->ok) {
        printf("%s\n", result->text);
    } else {
        printf("ERR %s\n", result->code);
    }
}

int handle_line(World *state, History *history, const char *line) {
    ParsedCommand command;
    parse_line(line, &command);
    if (command.overflow) {
        Result error = result_error("SYNTAX");
        print_result(&error);
        return 1;
    }
    if (command.command[0] == '\0') {
        return 1;
    }
    if (strcmp(command.command, "QUIT") == 0) {
        if (command.argc != 0) {
            Result error = result_error("SYNTAX");
            print_result(&error);
            return 1;
        }
        return 0;
    }
    if (strcmp(command.command, "INIT") == 0) {
        Result result = init_arena(state, &command);
        if (result.ok) {
            history_clear(history);
        }
        print_result(&result);
        return 1;
    }
    if (strcmp(command.command, "UNDO") == 0) {
        Result result;
        if (command.argc != 0) {
            result = result_error("SYNTAX");
        } else if (!ensure_ready(state)) {
            result = result_error("INIT");
        } else {
            char action[ACTION_MAX];
            if (!history_replay(history, state, action, sizeof(action))) {
                result = result_error("EMPTY");
            } else {
                char text[ACTION_MAX + 16];
                snprintf(text, sizeof(text), "OK UNDO %s", action);
                result = result_text(text);
            }
        }
        print_result(&result);
        return 1;
    }
    if (strcmp(command.command, "DEPLOY") == 0 ||
        strcmp(command.command, "DROP") == 0 ||
        strcmp(command.command, "MOVE") == 0 ||
        strcmp(command.command, "FIRE") == 0) {
        World snapshot = *state;
        Result result;
        if (strcmp(command.command, "DEPLOY") == 0) {
            result = deploy(state, &command);
        } else if (strcmp(command.command, "DROP") == 0) {
            result = drop_power(state, &command);
        } else if (strcmp(command.command, "MOVE") == 0) {
            result = move_tank(state, &command);
        } else {
            result = fire_shot(state, &command);
        }
        if (result.ok) {
            char action[ACTION_MAX];
            action_label(action, sizeof(action), command.command, &command);
            history_record(history, &snapshot, action);
        }
        print_result(&result);
        return 1;
    }
    Result result;
    if (strcmp(command.command, "QUERY") == 0) {
        result = query_tank(state, &command);
    } else if (strcmp(command.command, "RANK") == 0) {
        result = rank_tanks(state, &command);
    } else if (strcmp(command.command, "STATS") == 0) {
        result = arena_stats(state, &command);
    } else {
        result = result_error("SYNTAX");
    }
    print_result(&result);
    return 1;
}

int main(void) {
    World state;
    world_init(&state);
    History *history = (History *)calloc(1, sizeof(History));
    if (history == NULL) {
        return 1;
    }
    history_init(history);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!handle_line(&state, history, line)) {
            break;
        }
    }
    free(history);
    return 0;
}
