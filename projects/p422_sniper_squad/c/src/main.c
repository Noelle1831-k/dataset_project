/* Command router and stdin -> stdout execution loop. EOF/QUIT exit 0. */

#include "app.h"

static void dispatch(Game *game, const Toks *toks, Lines *out) {
    char verb[MAX_TOKLEN];
    upper_word(toks->items[0], verb);
    if (strcmp(verb, "INIT") == 0) {
        cmd_init(game, toks, out);
        return;
    }
    if (strcmp(verb, "SPAWN") == 0) {
        cmd_spawn(game, toks, out);
        return;
    }
    if (strcmp(verb, "SHOT") == 0) {
        cmd_shot(game, toks, out);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        cmd_undo(game, toks, out);
        return;
    }
    if (strcmp(verb, "QUERY") == 0) {
        cmd_query(game, toks, out);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        cmd_rank(game, toks, out);
        return;
    }
    if (strcmp(verb, "STATUS") == 0) {
        cmd_status(game, toks, out);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        cmd_stats(game, toks, out);
        return;
    }
    lines_err(out, "UNKNOWN_CMD");
}

int main(void) {
    static Game game;
    Lines *out = (Lines *)calloc(1, sizeof(Lines));
    if (out == NULL) {
        return 1;
    }
    game_init(&game);
    lines_init(out);
    char line[512];
    bool stopped = false;
    while (!stopped && fgets(line, (int)sizeof(line), stdin) != NULL) {
        Toks toks;
        split_tokens(line, &toks);
        if (toks.count == 0) {
            continue;
        }
        char verb[MAX_TOKLEN];
        upper_word(toks.items[0], verb);
        if (strcmp(verb, "QUIT") == 0) {
            if (toks.count != 1) {
                lines_err(out, "BAD_ARGS");
                continue;
            }
            lines_add(out, "BYE");
            stopped = true;
            break;
        }
        dispatch(&game, &toks, out);
    }
    int i = 0;
    while (i < out->count) {
        fputs(out->items[i], stdout);
        fputc('\n', stdout);
        i += 1;
    }
    free(out);
    return 0;
}
