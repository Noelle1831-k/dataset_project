#include "app.h"

static int dispatch(GameState *state, History *history, const char *verb, char *args[], int argc) {
    if (strcmp(verb, "INIT") == 0) {
        history_clear(history);
        return cmd_init(state, args, argc);
    }
    if (strcmp(verb, "UNDO") == 0) {
        GameState restored;
        if (!history_undo(history, &restored)) {
            return 0;
        }
        *state = restored;
        print_undo(state);
        return 1;
    }
    if (strcmp(verb, "LIST") == 0) {
        return cmd_list(state, args, argc);
    }
    if (strcmp(verb, "STATS") == 0) {
        cmd_stats(state, args, argc);
        return state->initialized && get_error()[0] == '\0';
    }
    if (!is_mutating(verb)) {
        set_error("CMD");
        return 0;
    }
    history_record(history, state);
    int ok = 0;
    if (strcmp(verb, "SPAWN") == 0) {
        ok = cmd_spawn(state, args, argc);
    } else if (strcmp(verb, "ATTACK") == 0) {
        ok = cmd_attack(state, args, argc);
    } else {
        ok = cmd_tick(state, args, argc);
    }
    if (!ok) {
        history_drop_last(history);
    }
    return ok;
}

int main(void) {
    char line[4096];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char *args[MAX_TOKENS];
    GameState state;
    History history;
    state_default(&state);
    history_clear(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        const char *verb = tokens[0];
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        int known = 1;
        if (!is_known_verb(verb)) {
            set_error("CMD");
            known = 0;
        }
        int index = 1;
        while (index < count) {
            args[index - 1] = tokens[index];
            index += 1;
        }
        int ok = 0;
        if (known) {
            set_error("");
            ok = dispatch(&state, &history, verb, args, count - 1);
        }
        if (!ok) {
            printf("ERR %s\n", get_error());
        }
    }
    return 0;
}
