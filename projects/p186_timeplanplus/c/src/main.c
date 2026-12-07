#include "app.h"

static int is_mutating(const char *verb) {
    if (strcmp(verb, "ADD_TASK") == 0 || strcmp(verb, "UPD_TASK") == 0) {
        return 1;
    }
    if (strcmp(verb, "DEL_TASK") == 0 || strcmp(verb, "LOG") == 0) {
        return 1;
    }
    if (strcmp(verb, "HABIT") == 0) {
        return 1;
    }
    return 0;
}

static void plan_command(AppState *state, const TokenList *tokens, char *out, size_t cap) {
    if (tokens->count != 2) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    int budget = 0;
    const char *code = check_bounded(tokens->tokens[1], 1, 100000, &budget);
    if (code != NULL) {
        snprintf(out, cap, "ERR %s", code);
        return;
    }
    format_plan(state, budget, out, cap);
}

static void top_command(AppState *state, const TokenList *tokens, char *out, size_t cap) {
    if (tokens->count != 2) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    int limit = 0;
    const char *code = check_bounded(tokens->tokens[1], 1, 1000, &limit);
    if (code != NULL) {
        snprintf(out, cap, "ERR %s", code);
        return;
    }
    format_top(state, limit, out, cap);
}

static void run_command(AppState *state, const TokenList *tokens, char *out, size_t cap) {
    const char *verb = tokens->tokens[0];
    const int mutating = is_mutating(verb);
    if (mutating) {
        push_snapshot(state);
    }
    if (strcmp(verb, "ADD_TASK") == 0) {
        do_add(state, tokens, out, cap);
    } else if (strcmp(verb, "UPD_TASK") == 0) {
        do_upd(state, tokens, out, cap);
    } else if (strcmp(verb, "DEL_TASK") == 0) {
        do_del(state, tokens, out, cap);
    } else if (strcmp(verb, "LOG") == 0) {
        do_log(state, tokens, out, cap);
    } else if (strcmp(verb, "HABIT") == 0) {
        do_habit(state, tokens, out, cap);
    } else if (strcmp(verb, "PLAN") == 0) {
        plan_command(state, tokens, out, cap);
    } else if (strcmp(verb, "TOP") == 0) {
        top_command(state, tokens, out, cap);
    } else if (strcmp(verb, "STATS") == 0) {
        if (tokens->count != 1) {
            snprintf(out, cap, "ERR BAD_ARGS");
        } else {
            format_stats(state, out, cap);
        }
    } else if (strcmp(verb, "UNDO") == 0) {
        if (tokens->count != 1) {
            snprintf(out, cap, "ERR BAD_ARGS");
        } else {
            do_undo(state, out, cap);
        }
    } else if (strcmp(verb, "REDO") == 0) {
        if (tokens->count != 1) {
            snprintf(out, cap, "ERR BAD_ARGS");
        } else {
            do_redo(state, out, cap);
        }
    } else {
        snprintf(out, cap, "ERR BAD_CMD");
    }
    if (mutating) {
        if (strncmp(out, "ERR ", 4) == 0) {
            state->undo_len -= 1;
            restore_state(state, &state->undo[state->undo_len]);
        } else {
            state->redo_len = 0;
        }
    }
}

int main(void) {
    static AppState state;
    static char output[OUT_LEN];
    char line[LINE_LEN];
    state_init(&state);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        TokenList tokens;
        split_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.tokens[0], "QUIT") == 0) {
            if (tokens.count != 1) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            break;
        }
        run_command(&state, &tokens, output, sizeof(output));
        printf("%s\n", output);
    }
    return 0;
}
