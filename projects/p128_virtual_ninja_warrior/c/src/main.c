#include "app.h"

static void cmd_init(GameState *state, const Tokens *tokens, LineBuf *out) {
    if (tokens->count != 4) {
        lb_push(out, "ERR ARGS");
        return;
    }
    int level = 0;
    int energy = 0;
    int stealth = 0;
    if (!parse_int(tokens->tokens[1], &level) ||
        !parse_int(tokens->tokens[2], &energy) ||
        !parse_int(tokens->tokens[3], &stealth)) {
        lb_push(out, "ERR ARGS");
        return;
    }
    if (!in_range(level, 1, 9)) {
        lb_push(out, "ERR RANGE");
        return;
    }
    if (!in_range(energy, 1, 9999)) {
        lb_push(out, "ERR RANGE");
        return;
    }
    if (!in_range(stealth, 0, 100)) {
        lb_push(out, "ERR RANGE");
        return;
    }
    state_reset(state, level, energy, stealth);
    char line[LINE_LEN];
    snprintf(line, sizeof(line), "OK INIT enemies=%d", state->enemy_count);
    lb_push(out, line);
}

static void cmd_engage(GameState *state, const Tokens *tokens, LineBuf *out) {
    if (tokens->count != 3) {
        lb_push(out, "ERR ARGS");
        return;
    }
    int enemy_id = 0;
    if (!parse_int(tokens->tokens[1], &enemy_id)) {
        lb_push(out, "ERR ARGS");
        return;
    }
    LineBuf tmp;
    tmp.count = 0;
    record_history(state);
    engage(state, enemy_id, tokens->tokens[2], &tmp);
    if (tmp.count > 0 && strncmp(tmp.lines[0], "ERR", 3) == 0) {
        state->history_count -= 1;
    }
    lb_push(out, tmp.lines[0]);
}

static void cmd_move(GameState *state, const Tokens *tokens, LineBuf *out) {
    if (tokens->count != 2) {
        lb_push(out, "ERR ARGS");
        return;
    }
    int steps = 0;
    if (!parse_int(tokens->tokens[1], &steps)) {
        lb_push(out, "ERR ARGS");
        return;
    }
    LineBuf tmp;
    tmp.count = 0;
    record_history(state);
    move_step(state, steps, &tmp);
    if (tmp.count > 0 && strncmp(tmp.lines[0], "ERR", 3) == 0) {
        state->history_count -= 1;
    }
    lb_push(out, tmp.lines[0]);
}

static void dispatch(GameState *state, const char *line, LineBuf *out) {
    Tokens tokens;
    tokenize_line(line, &tokens);
    if (tokens.count == 0) {
        return;
    }
    const char *verb = tokens.tokens[0];
    if (strcmp(verb, "INIT") == 0) {
        cmd_init(state, &tokens, out);
        return;
    }
    if (state->level == 0) {
        lb_push(out, "ERR STATE");
        return;
    }
    if (strcmp(verb, "ENGAGE") == 0) {
        cmd_engage(state, &tokens, out);
        return;
    }
    if (strcmp(verb, "MOVE") == 0) {
        cmd_move(state, &tokens, out);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (tokens.count != 1) {
            lb_push(out, "ERR ARGS");
            return;
        }
        int tick = 0;
        if (!undo_state(state, &tick)) {
            lb_push(out, "ERR HISTORY");
            return;
        }
        char line[LINE_LEN];
        snprintf(line, sizeof(line), "OK UNDO tick=%d", tick);
        lb_push(out, line);
        return;
    }
    if (strcmp(verb, "QUERY") == 0) {
        query_dispatch(state, &tokens, out);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (tokens.count != 1) {
            lb_push(out, "ERR ARGS");
            return;
        }
        char line[LINE_LEN];
        stats_line(state, line, sizeof(line));
        lb_push(out, line);
        return;
    }
    if (strcmp(verb, "STATE") == 0) {
        if (tokens.count != 1) {
            lb_push(out, "ERR ARGS");
            return;
        }
        char line[LINE_LEN];
        state_line(state, line, sizeof(line));
        lb_push(out, line);
        return;
    }
    lb_push(out, "ERR CMD");
}

int main(void) {
    GameState state = new_state();
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 1 && strcmp(tokens.tokens[0], "QUIT") == 0) {
            printf("OK QUIT\n");
            break;
        }
        LineBuf out;
        out.count = 0;
        dispatch(&state, line, &out);
        for (int index = 0; index < out.count; index += 1) {
            printf("%s\n", out.lines[index]);
        }
    }
    return 0;
}
