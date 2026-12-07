#include "app.h"

static void dispatch(const Tokens *tokens, const char *command, State *state, History *history, Lines *out) {
    if (strcmp(command, "INIT") == 0) {
        do_init(tokens, state, out);
        if (!lines_is_error(out)) {
            clear_history(history);
        }
        return;
    }
    if (strcmp(command, "STEP") == 0 || strcmp(command, "INVEST") == 0 || strcmp(command, "PRICE") == 0) {
        State saved;
        copy_state(&saved, state);
        if (strcmp(command, "STEP") == 0) {
            do_step(tokens, state, out);
        } else if (strcmp(command, "INVEST") == 0) {
            do_invest(tokens, state, out);
        } else {
            do_price(tokens, state, out);
        }
        if (!lines_is_error(out)) {
            record_action(history, command, &saved);
        }
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (tokens->count != 1) {
            lines_reset(out);
            lines_push(out, "ERR SYNTAX");
            return;
        }
        undo_action(history, state, out);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        do_query(tokens, state, history, out);
        return;
    }
    if (strcmp(command, "STATS") == 0 || strcmp(command, "EVAL") == 0 || strcmp(command, "RANK") == 0) {
        lines_reset(out);
        if (tokens->count != 1) {
            lines_push(out, "ERR SYNTAX");
            return;
        }
        if (!state->initialized) {
            lines_push(out, "ERR NO_INIT");
            return;
        }
        if (strcmp(command, "STATS") == 0) {
            stats_lines(state, out);
        } else if (strcmp(command, "EVAL") == 0) {
            eval_lines(state, out);
        } else {
            rank_lines(state, out);
        }
        return;
    }
    lines_reset(out);
    lines_push(out, "ERR UNKNOWN");
}

int main(void) {
    State state;
    History history;
    new_state(&state);
    init_history(&history);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        if (!split_tokens(line, &tokens)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        char command[MAX_TOKEN_LEN];
        upper_copy(command, tokens.tokens[0], MAX_TOKEN_LEN);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        Lines out;
        lines_reset(&out);
        dispatch(&tokens, command, &state, &history, &out);
        int index = 0;
        while (index < out.count) {
            printf("%s\n", out.lines[index]);
            index += 1;
        }
    }
    return 0;
}
