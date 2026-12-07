#include "app.h"

static void set_text(char *out, size_t cap, const char *text) {
    snprintf(out, cap, "%s", text);
}

static void upper_command(const char *source, char *target) {
    int i = 0;
    while (source[i] != '\0' && i < TOKEN_LEN - 1) {
        target[i] = (char)toupper((unsigned char)source[i]);
        i += 1;
    }
    target[i] = '\0';
}

static int coordinate_safe(long long value) {
    return value >= -1000000LL && value <= 1000000LL;
}

void dispatch(Game *game, int *has_game, const TokenList *tokens,
    char *out, size_t cap, int *stop) {
    char command[TOKEN_LEN];
    long long values[8];
    const char *error = NULL;
    out[0] = '\0';
    *stop = 0;
    upper_command(tokens->words[0], command);
    if (strcmp(command, "INIT") == 0) {
        *has_game = 0;
        error = token_error(tokens, 5);
        if (error != NULL) {
            set_text(out, cap, error);
            return;
        }
        if (!parse_ints(tokens, 5, values)) {
            set_text(out, cap, "ERR ARGS");
            return;
        }
        if (!valid_init(values[0], values[1], values[2],
            values[3], values[4])) {
            set_text(out, cap, "ERR RANGE");
            return;
        }
        int rows = (int)values[0];
        int cols = (int)values[1];
        int moves = (int)values[2];
        int level = (int)values[3];
        int seed = (int)values[4];
        game_init(game, rows, cols, moves, level, seed);
        *has_game = 1;
        snprintf(out, cap,
            "OK INIT rows=%d cols=%d moves=%d level=%d target=%d",
            rows, cols, moves, level, game->target);
        return;
    }
    if (strcmp(command, "QUIT") == 0) {
        if (tokens->count != 1) {
            set_text(out, cap, "ERR ARGS");
            return;
        }
        set_text(out, cap, "BYE");
        *stop = 1;
        return;
    }
    if (!*has_game) {
        set_text(out, cap, "ERR NO_STATE");
        return;
    }
    if (strcmp(command, "SWAP") == 0) {
        error = token_error(tokens, 4);
        if (error != NULL) {
            set_text(out, cap, error);
            return;
        }
        if (!parse_ints(tokens, 4, values)) {
            set_text(out, cap, "ERR ARGS");
            return;
        }
        if (!coordinate_safe(values[0]) || !coordinate_safe(values[1]) ||
            !coordinate_safe(values[2]) || !coordinate_safe(values[3])) {
            set_text(out, cap, "ERR BOUNDS");
            return;
        }
        SwapResult result = apply_swap(game, (int)values[0], (int)values[1],
            (int)values[2], (int)values[3]);
        if (!result.ok) {
            set_text(out, cap, result.code);
            return;
        }
        snprintf(out, cap,
            "OK SWAP gain=%d score=%d moves=%d combo=%d cleared=%d",
            result.data.gain, result.data.score, result.data.moves,
            result.data.combo, result.data.cleared);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (tokens->count != 1) {
            set_text(out, cap, "ERR ARGS");
            return;
        }
        if (!undo(game)) {
            set_text(out, cap, "ERR NO_UNDO");
            return;
        }
        snprintf(out, cap, "OK UNDO score=%d moves=%d cleared=%d",
            game->score, game->moves, game->total_cleared);
        return;
    }
    if (strcmp(command, "CELL") == 0) {
        error = token_error(tokens, 2);
        if (error != NULL) {
            set_text(out, cap, error);
            return;
        }
        if (!parse_ints(tokens, 2, values)) {
            set_text(out, cap, "ERR ARGS");
            return;
        }
        if (!coordinate_safe(values[0]) || !coordinate_safe(values[1])) {
            set_text(out, cap, "ERR BOUNDS");
            return;
        }
        cell_query(game, (int)values[0], (int)values[1], out, cap);
        return;
    }
    if (strcmp(command, "STATE") == 0) {
        if (tokens->count != 1) {
            set_text(out, cap, "ERR ARGS");
            return;
        }
        state_query(game, out, cap);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (tokens->count != 1) {
            set_text(out, cap, "ERR ARGS");
            return;
        }
        stats_text(game, out, cap);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        error = token_error(tokens, 1);
        if (error != NULL) {
            set_text(out, cap, error);
            return;
        }
        if (!parse_ints(tokens, 1, values)) {
            set_text(out, cap, "ERR ARGS");
            return;
        }
        if (!valid_rank(values[0])) {
            set_text(out, cap, "ERR RANK_K");
            return;
        }
        rank_query(game, (int)values[0], out, cap);
        return;
    }
    set_text(out, cap, "ERR UNKNOWN");
}

int main(void) {
    Game *game = (Game *)calloc(1, sizeof(Game));
    if (game == NULL) {
        return 1;
    }
    char line[2048];
    int has_game = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        split_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        char out[OUT_SIZE];
        int stop = 0;
        dispatch(game, &has_game, &tokens, out, sizeof(out), &stop);
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
        if (stop) {
            break;
        }
    }
    free(game);
    return 0;
}
