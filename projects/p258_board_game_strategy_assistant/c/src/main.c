#include "app.h"

static void move_command(GameState *state, Snapshot *history, int *depth,
                         const ParsedLine *line) {
    int pid;
    int steps;
    int invest;
    MutationResult result;
    Snapshot snapshot;
    if (line->argc != 3 || !parse_int(line->args[0], 1, 6, &pid) ||
        !parse_int(line->args[1], 1, 6, &steps) ||
        !parse_int(line->args[2], 0, 10, &invest)) {
        printf("ERR ARG\n");
        return;
    }
    if (!state->initialized) {
        printf("ERR NO_GAME\n");
        return;
    }
    snapshot = capture_state(state, "MOVE");
    result = apply_move(state, pid, steps, invest);
    if (!result.ok) {
        printf("%s\n", result.error);
        return;
    }
    push_history(history, depth, &snapshot);
    printf("OK MOVE %d %d %d %d %d %d %d\n", pid, result.plan.from,
           result.plan.to, result.plan.gain, result.plan.lap,
           result.plan.energy, result.plan.score);
}

static void drop_command(GameState *state, Snapshot *history, int *depth,
                         const ParsedLine *line) {
    int pid;
    MutationResult result;
    Snapshot snapshot;
    if (!parse_single(line, 1, 6, &pid)) {
        printf("ERR ARG\n");
        return;
    }
    if (!state->initialized) {
        printf("ERR NO_GAME\n");
        return;
    }
    snapshot = capture_state(state, "DROP");
    result = drop_player(state, pid);
    if (!result.ok) {
        printf("%s\n", result.error);
        return;
    }
    push_history(history, depth, &snapshot);
    printf("OK DROP %d\n", pid);
}

static void strategy_command(const GameState *state, const ParsedLine *line) {
    int pid;
    StrategyTip tip;
    if (!parse_single(line, 1, 6, &pid)) {
        printf("ERR ARG\n");
        return;
    }
    if (!state->initialized) {
        printf("ERR NO_GAME\n");
        return;
    }
    if (!choose_strategy(state, pid, &tip)) {
        printf("ERR NO_PLAYER\n");
        return;
    }
    printf("TIP %d %d %d %d %d %s\n", pid, tip.steps, tip.invest, tip.score,
           tip.energy, tip.code);
}

static void print_rows(const Player *players, int count) {
    int i;
    char row[128];
    for (i = 0; i < count; i += 1) {
        format_row(&players[i], row, sizeof(row));
        printf("%s\n", row);
    }
}

static bool word_is(const char *word, const char *expected) {
    char upper[32];
    int i;
    int length = (int)strlen(word);
    if (length >= (int)sizeof(upper)) {
        return false;
    }
    for (i = 0; i <= length; i += 1) {
        upper[i] = (char)toupper((unsigned char)word[i]);
    }
    return strcmp(upper, expected) == 0;
}

static void query_command(const GameState *state, const ParsedLine *line) {
    Player selected[MAX_PLAYERS];
    int count;
    int value;
    if (!state->initialized) {
        printf("ERR NO_GAME\n");
        return;
    }
    if (line->argc == 1) {
        if (word_is(line->args[0], "ALL")) {
            query_all(state, selected, &count);
            printf("BOARD %d %d\n", state_count(state), state->target);
            print_rows(selected, count);
            return;
        }
        if (!parse_int(line->args[0], 1, 6, &value)) {
            printf("ERR ARG\n");
            return;
        }
        {
            Player *player = state_find((GameState *)state, value);
            if (player == NULL) {
                printf("ERR NO_PLAYER\n");
                return;
            }
            printf("PLAYER %d %d %d %d %d %d\n", player->pid, player->pos,
                   player->energy, player->score, player->laps, player->moves);
        }
        return;
    }
    if (line->argc == 2 && word_is(line->args[0], "SCORE")) {
        if (!parse_int(line->args[1], -100000, 100000, &value)) {
            printf("ERR ARG\n");
            return;
        }
        query_score(state, value, selected, &count);
        printf("RESULT %d\n", count);
        print_rows(selected, count);
        return;
    }
    if (line->argc == 2 && word_is(line->args[0], "TOP")) {
        if (!parse_int(line->args[1], 1, 6, &value)) {
            printf("ERR ARG\n");
            return;
        }
        query_top(state, value, selected, &count);
        printf("RESULT %d\n", count);
        print_rows(selected, count);
        return;
    }
    printf("ERR ARG\n");
}

static bool handle_line(GameState *state, Snapshot *history, int *depth,
                        const ParsedLine *line) {
    if (line->command[0] == '\0') {
        return true;
    }
    if (strcmp(line->command, "QUIT") == 0) {
        return false;
    }
    if (strcmp(line->command, "INIT") == 0) {
        int count;
        int target;
        if (!parse_pair(line, 1, 6, 10, 500, &count, &target)) {
            printf("ERR ARG\n");
            return true;
        }
        state_reset(state, count, target);
        clear_history(depth);
        printf("OK INIT players=%d target=%d\n", count, target);
        return true;
    }
    if (strcmp(line->command, "MOVE") == 0) {
        move_command(state, history, depth, line);
        return true;
    }
    if (strcmp(line->command, "DROP") == 0) {
        drop_command(state, history, depth, line);
        return true;
    }
    if (strcmp(line->command, "STRAT") == 0) {
        strategy_command(state, line);
        return true;
    }
    if (strcmp(line->command, "UNDO") == 0) {
        char action[8];
        if (line->argc != 0) {
            printf("ERR ARG\n");
            return true;
        }
        if (!state->initialized) {
            printf("ERR NO_GAME\n");
            return true;
        }
        if (undo_history(history, depth, state, action)) {
            printf("OK UNDO %s\n", action);
        } else {
            printf("ERR NO_HISTORY\n");
        }
        return true;
    }
    if (strcmp(line->command, "QUERY") == 0) {
        query_command(state, line);
        return true;
    }
    if (strcmp(line->command, "STATS") == 0) {
        Stats stats;
        char text[160];
        if (line->argc != 0) {
            printf("ERR ARG\n");
            return true;
        }
        if (!state->initialized) {
            printf("ERR NO_GAME\n");
            return true;
        }
        stats = compute_stats(state);
        format_stats(&stats, text, sizeof(text));
        printf("%s\n", text);
        return true;
    }
    printf("ERR UNKNOWN\n");
    return true;
}

int main(void) {
    GameState state;
    Snapshot history[MAX_HISTORY];
    ParsedLine line;
    int depth = 0;
    char input[512];
    state.initialized = false;
    state.target = 0;
    state.count = 0;
    while (fgets(input, sizeof(input), stdin) != NULL) {
        parse_line(input, &line);
        if (!handle_line(&state, history, &depth, &line)) {
            break;
        }
    }
    return 0;
}
