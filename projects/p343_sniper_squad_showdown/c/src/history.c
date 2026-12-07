#include "app.h"

void history_push(State *state, State *stack, int *depth) {
    if (*depth >= MAX_HISTORY) {
        int i = 1;
        while (i < *depth) {
            stack[i - 1] = stack[i];
            i += 1;
        }
        *depth -= 1;
    }
    store_clone_state(&stack[*depth], state);
    *depth += 1;
}

int history_undo(State *state, State *stack, int *depth, int count) {
    int used = 0;
    while (used < count && *depth > 0) {
        *depth -= 1;
        store_clone_state(state, &stack[*depth]);
        used += 1;
    }
    return used;
}

void history_cmd_undo(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count,
                      State *stack, int *depth, Out *out) {
    if (count != 2) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int want = 0;
    if (!parser_parse_range(toks[1], 1, 32, &want)) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    if (*depth == 0) {
        out_add(out, "ERR STATE");
        return;
    }
    int used = history_undo(state, stack, depth, want);
    char line[OUT_LINE];
    snprintf(line, sizeof(line), "OK UNDO %d tick %d", used, state->tick);
    out_add(out, line);
}

bool history_is_mutating(const char *command) {
    if (strcmp(command, "RECRUIT") == 0 || strcmp(command, "TARGET") == 0) {
        return true;
    }
    return strcmp(command, "PLAN") == 0 || strcmp(command, "STEP") == 0;
}
