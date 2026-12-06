#include "app.h"

void undo_line(State *state, char *out, int capacity) {
    char kind = history_undo(state);
    if (kind == '\0') {
        snprintf(out, (size_t)capacity, "ERR NO_HISTORY");
        return;
    }
    state->undos += 1;
    const char *label = "STEP";
    if (kind == 'P') {
        label = "PLACE";
    } else if (kind == 'R') {
        label = "ROTATE";
    }
    snprintf(out, (size_t)capacity,
             "OK UNDO %s moves=%d arrows=%d pos=%d,%d",
             label, state->moves, state->arrow_count,
             state->pos_x + 1, state->pos_y + 1);
}

void dispatch(State *state, const TokenList *tokens, const TokenList *args,
              char *out, int capacity, int *stop) {
    *stop = 0;
    const char *command = tokens->items[0];
    if (strcmp(command, "QUIT") == 0) {
        if (args->count != 0) {
            snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
            return;
        }
        *stop = 1;
        return;
    }
    state->commands += 1;
    if (strcmp(command, "INIT") == 0) {
        do_init(state, args, out, capacity);
        return;
    }
    if (!state->active) {
        snprintf(out, (size_t)capacity, "ERR NO_INIT");
        return;
    }
    if (strcmp(command, "PLACE") == 0) {
        do_place(state, args, out, capacity);
        return;
    }
    if (strcmp(command, "ROTATE") == 0) {
        do_rotate(state, args, out, capacity);
        return;
    }
    if (strcmp(command, "STEP") == 0) {
        do_step(state, args, out, capacity);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (args->count != 0) {
            snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
            return;
        }
        undo_line(state, out, capacity);
        return;
    }
    if (strcmp(command, "EVAL") == 0) {
        if (args->count != 0) {
            snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
            return;
        }
        eval_line(state, out, capacity);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (args->count != 0) {
            snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
            return;
        }
        stats_line(state, out, capacity);
        return;
    }
    snprintf(out, (size_t)capacity, "ERR UNKNOWN");
}

int main(void) {
    State state;
    state_init(&state);
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        split_tokens(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        TokenList args;
        args.count = tokens.count - 1;
        for (int index = 0; index < args.count; index += 1) {
            size_t length = strlen(tokens.items[index + 1]);
            if (length >= TOKEN_LEN) {
                length = TOKEN_LEN - 1;
            }
            memcpy(args.items[index], tokens.items[index + 1], length);
            args.items[index][length] = '\0';
        }
        char out[256];
        out[0] = '\0';
        int stop = 0;
        dispatch(&state, &tokens, &args, out, (int)sizeof(out), &stop);
        if (stop) {
            break;
        }
        if (strncmp(out, "ERR", 3) == 0) {
            state.errors += 1;
        } else {
            state.valid += 1;
        }
        printf("%s\n", out);
    }
    return 0;
}
