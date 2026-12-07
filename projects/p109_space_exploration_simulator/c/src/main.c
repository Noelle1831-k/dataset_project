#include "app.h"

static void finish_line(char *out, size_t cap) {
    size_t used = strlen(out);
    if (used + 1 < cap) {
        out[used] = '\n';
        out[used + 1] = '\0';
    }
}

static void cmd_init(Game *game, char tokens[][MAX_TOKEN_LEN], int count,
                     char *out, size_t cap) {
    if (count != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int credits = 0;
    int fuel = 0;
    if (!parse_int(tokens[1], 0, 1000000, &credits) ||
        !parse_int(tokens[2], 0, 1000000, &fuel)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    reset_game(game, credits, fuel);
    snprintf(out, cap, "OK INIT credits=%d fuel=%d", credits, fuel);
}

static bool dispatch(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap) {
    to_upper(tokens[0]);
    if (strcmp(tokens[0], "QUIT") == 0) {
        return true;
    }
    if (strcmp(tokens[0], "INIT") == 0) {
        cmd_init(game, tokens, count, out, cap);
        finish_line(out, cap);
        return false;
    }
    bool known = strcmp(tokens[0], "BUILD") == 0 || strcmp(tokens[0], "RESEARCH") == 0 ||
                 strcmp(tokens[0], "COLONY") == 0 || strcmp(tokens[0], "RAID") == 0 ||
                 strcmp(tokens[0], "UNDO") == 0 || strcmp(tokens[0], "QUERY") == 0 ||
                 strcmp(tokens[0], "STATS") == 0;
    if (!known) {
        snprintf(out, cap, "ERR SYNTAX");
        finish_line(out, cap);
        return false;
    }
    if (!game->ready) {
        snprintf(out, cap, "ERR STATE");
        finish_line(out, cap);
        return false;
    }
    if (strcmp(tokens[0], "BUILD") == 0) {
        cmd_build(game, tokens, count, out, cap);
    } else if (strcmp(tokens[0], "RESEARCH") == 0) {
        cmd_research(game, tokens, count, out, cap);
    } else if (strcmp(tokens[0], "COLONY") == 0) {
        cmd_colony(game, tokens, count, out, cap);
    } else if (strcmp(tokens[0], "RAID") == 0) {
        cmd_raid(game, tokens, count, out, cap);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            snprintf(out, cap, "ERR SYNTAX");
        } else {
            cmd_undo(game, out, cap);
        }
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        cmd_query(game, tokens, count, out, cap);
        return false;
    } else {
        if (count != 1) {
            snprintf(out, cap, "ERR SYNTAX");
        } else {
            stats_line(game, out, cap);
        }
    }
    finish_line(out, cap);
    return false;
}

int main(void) {
    Game game;
    memset(&game, 0, sizeof(game));
    char line[512];
    char out[OUT_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        out[0] = '\0';
        bool quit = dispatch(&game, tokens, count, out, sizeof(out));
        if (quit) {
            break;
        }
        if (out[0] != '\0') {
            printf("%s", out);
        }
    }
    free(game.past);
    return 0;
}
