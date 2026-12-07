#include "app.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void extract_args(const TokenList *tokens, TokenList *args) {
    args->count = 0;
    for (int i = 1; i < tokens->count && args->count < MAX_TOKENS; i += 1) {
        strcpy(args->items[args->count], tokens->items[i]);
        args->count += 1;
    }
}

static void cmd_init(Game *game, const TokenList *args) {
    int values[MAX_TOKENS];
    if (args->count != 6) {
        print_error("BAD_ARGS");
        return;
    }
    if (parse_many_int_tokens(args, values, MAX_TOKENS) < 0) {
        print_error("BAD_ARGS");
        return;
    }
    int w = values[0];
    int h = values[1];
    int colors = values[2];
    int seed = values[3];
    int moves = values[4];
    int target = values[5];
    if (!(w >= 3 && w <= 10 && h >= 3 && h <= 10 && colors >= 3 && colors <= 6)) {
        print_error("BAD_INIT");
        return;
    }
    if (!(seed >= 0 && seed <= 999999 && moves >= 1 && moves <= 100 &&
          target >= 1 && target <= 1000)) {
        print_error("BAD_INIT");
        return;
    }
    reset_game(game, w, h, colors, seed, moves, target);
    printf("OK INIT %d %d %d %d %d\n", w, h, colors, moves, target);
}

static void cmd_swap(Game *game, const TokenList *args) {
    int values[MAX_TOKENS];
    SwapResult result;
    if (args->count != 4) {
        print_error("BAD_ARGS");
        return;
    }
    if (parse_many_int_tokens(args, values, MAX_TOKENS) < 0) {
        print_error("BAD_ARGS");
        return;
    }
    const char *code = attempt_swap(game, values[0], values[1], values[2], values[3], &result);
    if (code[0] != '\0') {
        print_error(code);
        return;
    }
    printf("OK SWAP %d %d %d %d %d %s\n", result.removed, result.gained,
           result.chain, result.score, result.moves, status_name(result.status));
}

static void cmd_set(Game *game, const TokenList *args) {
    int values[MAX_TOKENS];
    if (args->count != 3) {
        print_error("BAD_ARGS");
        return;
    }
    if (parse_many_int_tokens(args, values, MAX_TOKENS) < 0) {
        print_error("BAD_ARGS");
        return;
    }
    const char *code = paint_cell(game, values[0], values[1], values[2]);
    if (code[0] != '\0') {
        print_error(code);
        return;
    }
    printf("OK SET %d %d %d\n", values[0], values[1], values[2]);
}

static void cmd_undo(Game *game, const TokenList *args) {
    if (args->count != 0) {
        print_error("BAD_ARGS");
        return;
    }
    const char *code = undo_game(game);
    if (code[0] != '\0') {
        print_error(code);
        return;
    }
    printf("OK UNDO %d %d %s\n", game->score, game->moves_left,
           status_name(game->status));
}

static void cmd_state(Game *game, const TokenList *args) {
    char buffer[512];
    if (args->count != 0) {
        print_error("BAD_ARGS");
        return;
    }
    if (!game->active) {
        print_error("NOT_INITIALIZED");
        return;
    }
    format_state_header(game, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    for (int r = 0; r < game->h; r += 1) {
        format_row(game, r, buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
}

static void cmd_scan(Game *game, const TokenList *args) {
    Candidate candidates[MAX_CANDIDATES];
    char buffer[512];
    if (args->count != 0) {
        print_error("BAD_ARGS");
        return;
    }
    if (!game->active) {
        print_error("NOT_INITIALIZED");
        return;
    }
    int count = available_swaps(game, candidates, MAX_CANDIDATES);
    format_scan_line(candidates, count, buffer, sizeof(buffer));
    printf("%s\n", buffer);
}

static void cmd_stats(Game *game, const TokenList *args) {
    char buffer[512];
    int counts[MAX_CELLS];
    if (args->count != 0) {
        print_error("BAD_ARGS");
        return;
    }
    if (!game->active) {
        print_error("NOT_INITIALIZED");
        return;
    }
    format_stats_header(game, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    format_colors_line(game, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    color_counts(game, counts);
    int top = top_color(counts, game->colors);
    printf("TOP %d %d\n", top, counts[top]);
}

static bool run_line(Game *game, const char *line) {
    TokenList tokens;
    TokenList args;
    tokenize_line(line, &tokens);
    if (tokens.count == 0) {
        return true;
    }
    upper_text(tokens.items[0]);
    extract_args(&tokens, &args);
    const char *command = tokens.items[0];
    if (strcmp(command, "QUIT") == 0 || strcmp(command, "EOF") == 0) {
        return false;
    }
    if (strcmp(command, "INIT") == 0) {
        cmd_init(game, &args);
    } else if (strcmp(command, "SWAP") == 0) {
        cmd_swap(game, &args);
    } else if (strcmp(command, "SET") == 0) {
        cmd_set(game, &args);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(game, &args);
    } else if (strcmp(command, "STATE") == 0) {
        cmd_state(game, &args);
    } else if (strcmp(command, "SCAN") == 0) {
        cmd_scan(game, &args);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(game, &args);
    } else {
        print_error("UNKNOWN_CMD");
    }
    return true;
}

int main(void) {
    static Game game;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!run_line(&game, line)) {
            break;
        }
    }
    return 0;
}
