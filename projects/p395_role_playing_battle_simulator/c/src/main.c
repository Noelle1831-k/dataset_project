#include "app.h"

static const char *dispatch(Battle *battle, History *history,
                            char **tokens, int count, char *out, size_t cap) {
    const char *command = tokens[0];
    char **args = tokens + 1;
    int arg_count = count - 1;
    if (strcmp(command, "ADD") == 0) {
        return add_character(battle, history, args, arg_count, out, cap);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return update_character(battle, history, args, arg_count, out, cap);
    }
    if (strcmp(command, "DELETE") == 0) {
        return delete_character(battle, history, args, arg_count, out, cap);
    }
    if (strcmp(command, "STEP") == 0) {
        return step_battle(battle, history, args, arg_count, out, cap);
    }
    if (strcmp(command, "QUERY") == 0) {
        return run_query(battle, args, arg_count, out, cap);
    }
    if (strcmp(command, "RANK") == 0) {
        return run_rank(battle, args, arg_count, out, cap);
    }
    if (strcmp(command, "STATS") == 0) {
        return run_stats(battle, args, arg_count, out, cap);
    }
    if (strcmp(command, "UNDO") == 0) {
        return undo_command(battle, history, args, arg_count, out, cap);
    }
    return "ERR_CMD";
}

int main(void) {
    Battle battle;
    History history;
    battle_init(&battle);
    history_init(&history);
    char line[4096];
    char out[OUT_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[32];
        int count = tokenize_line(line, tokens, 32);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR ARG_COUNT\n");
            continue;
        }
        const char *error = dispatch(&battle, &history, tokens, count, out, OUT_CAP);
        if (error != NULL) {
            printf("%s\n", error);
        } else if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    return 0;
}
