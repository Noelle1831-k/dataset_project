#include "app.h"

void handle_command(GameState *state, History *history, const char *command,
                    char tokens[][MAX_TOKEN], int count, char *out, size_t cap) {
    if (strcmp(command, "INIT") == 0) {
        int territories = 0;
        if (!require_arity(count, 2)) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        if (!parse_uint(tokens[1], &territories) || territories < 1 ||
            territories > MAX_PROV) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        new_game(state, territories);
        clear_history(history);
        snprintf(out, cap, "OK INIT %d", territories);
        return;
    }
    if (state->n <= 0) {
        snprintf(out, cap, "ERR STATE");
        return;
    }
    if (strcmp(command, "RECRUIT") == 0) {
        int pid = 0;
        int units = 0;
        if (!require_arity(count, 3)) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        if (!parse_uint(tokens[1], &pid) || !parse_uint(tokens[2], &units)) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        recruit(state, history, pid, units, out, cap);
        return;
    }
    if (strcmp(command, "ATTACK") == 0) {
        int source = 0;
        int target = 0;
        int units = 0;
        if (!require_arity(count, 4)) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        if (!parse_uint(tokens[1], &source) || !parse_uint(tokens[2], &target) ||
            !parse_uint(tokens[3], &units)) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        attack(state, history, source, target, units, out, cap);
        return;
    }
    if (strcmp(command, "FORTIFY") == 0) {
        int pid = 0;
        int points = 0;
        if (!require_arity(count, 3)) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        if (!parse_uint(tokens[1], &pid) || !parse_uint(tokens[2], &points)) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        fortify(state, history, pid, points, out, cap);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        dispatch_query(state, tokens, count, out, cap);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        int k = 0;
        if (!require_arity(count, 2)) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        if (!parse_uint(tokens[1], &k)) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        rank_command(state, k, out, cap);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        stats_command(state, out, cap);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        if (!undo_history(history, state)) {
            snprintf(out, cap, "ERR NOUNDO");
            return;
        }
        snprintf(out, cap, "OK UNDO %d", state->turns);
        return;
    }
    snprintf(out, cap, "ERR SYNTAX");
}

int main(void) {
    GameState state;
    History history;
    char line[512];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char out[MAX_OUTPUT];
    memset(&state, 0, sizeof(state));
    memset(&history, 0, sizeof(history));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        uppercase(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        handle_command(&state, &history, tokens[0], tokens, count, out,
                       sizeof(out));
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    return 0;
}
