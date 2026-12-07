#include "app.h"

static void upper_word(char *text) {
    size_t i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);
        }
        i += 1;
    }
}

static bool run_line(State *state, State *stack, int *depth,
                     const char *line, Out *out) {
    char toks[MAX_TOKENS][TOKEN_MAX];
    int count = parser_tokenize(line, toks, MAX_TOKENS);
    if (count == 0) {
        return true;
    }
    char cmd[TOKEN_MAX];
    snprintf(cmd, sizeof(cmd), "%s", toks[0]);
    upper_word(cmd);
    if (strcmp(cmd, "QUIT") == 0) {
        return false;
    }
    if (strcmp(cmd, "INIT") == 0) {
        mutations_cmd_init(state, toks, count, out);
        return true;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        history_cmd_undo(state, toks, count, stack, depth, out);
        return true;
    }
    bool snapshot = false;
    if (history_is_mutating(cmd)) {
        history_push(state, stack, depth);
        snapshot = true;
    }
    bool known = true;
    if (strcmp(cmd, "RECRUIT") == 0) {
        mutations_cmd_recruit(state, toks, count, out);
    } else if (strcmp(cmd, "TARGET") == 0) {
        mutations_cmd_target(state, toks, count, out);
    } else if (strcmp(cmd, "PLAN") == 0) {
        mutations_cmd_plan(state, toks, count, out);
    } else if (strcmp(cmd, "STEP") == 0) {
        mutations_cmd_step(state, toks, count, out);
    } else if (strcmp(cmd, "QUERY") == 0) {
        query_dispatch(state, toks, count, out);
    } else {
        known = false;
    }
    if (!known) {
        if (snapshot) {
            *depth -= 1;
        }
        out_add(out, "ERR UNKNOWN");
        return true;
    }
    if (snapshot && *depth > 0 && out->count > 0 &&
        strncmp(out->lines[0], "ERR ", 4) == 0) {
        *depth -= 1;
    }
    return true;
}

int main(void) {
    State state;
    store_new_state(&state);
    State stack[MAX_HISTORY];
    int depth = 0;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Out out;
        out.count = 0;
        bool alive = run_line(&state, stack, &depth, line, &out);
        int i = 0;
        while (i < out.count) {
            fputs(out.lines[i], stdout);
            fputc('\n', stdout);
            i += 1;
        }
        if (!alive) {
            break;
        }
    }
    return 0;
}
