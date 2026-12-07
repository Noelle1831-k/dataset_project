#include "app.h"

static int search_mode(const char *token) {
    if (strcmp(token, "theme") == 0) {
        return 1;
    }
    if (strcmp(token, "players") == 0) {
        return 2;
    }
    if (strcmp(token, "cxmax") == 0) {
        return 3;
    }
    if (strcmp(token, "durmax") == 0) {
        return 4;
    }
    if (strcmp(token, "ratingmin") == 0) {
        return 5;
    }
    return 0;
}

int search_matches(const Game *game, int mode, const char *needle, int bound) {
    if (mode == 1) {
        return strcmp(game->theme, needle) == 0;
    }
    if (mode == 2) {
        return game->minp <= bound && bound <= game->maxp;
    }
    if (mode == 3) {
        return game->cx <= bound;
    }
    if (mode == 4) {
        return game->dur <= bound;
    }
    if (mode == 5) {
        return game->rating >= bound;
    }
    return 0;
}

static int compare_rows(const void *left, const void *right) {
    const Game *a = (const Game *)left;
    const Game *b = (const Game *)right;
    if (a->rating != b->rating) {
        return b->rating - a->rating;
    }
    return strcmp(a->id, b->id);
}

void cmd_search(Store *store, char **toks, int ntok, Out *out) {
    static Game hits[MAX_GAMES];
    int count = 0;
    int index = 0;
    int mode = 0;
    int bound = 0;
    const char *needle = NULL;
    char line[OUT_LINE_LEN];
    if (ntok != 3) {
        out_add(out, "ERR BAD_ARGS");
        return;
    }
    mode = search_mode(toks[1]);
    if (mode == 0) {
        out_add(out, "ERR BAD_FIELD");
        return;
    }
    needle = toks[2];
    if (mode == 1) {
        if (!is_word(needle, MAX_THEME_LEN)) {
            out_add(out, "ERR BAD_VALUE");
            return;
        }
    } else if (!parse_int_strict(needle, &bound)) {
        out_add(out, "ERR BAD_VALUE");
        return;
    }
    while (index < store->count) {
        if (search_matches(&store->games[index], mode, needle, bound)) {
            game_copy(&hits[count], &store->games[index]);
            count += 1;
        }
        index += 1;
    }
    qsort(hits, (size_t)count, sizeof(Game), compare_rows);
    snprintf(line, sizeof line, "SEARCH %d", count);
    out_add(out, line);
    index = 0;
    while (index < count) {
        snprintf(line, sizeof line, "%s %s %d %d %d", hits[index].id, hits[index].name,
                 hits[index].rating, hits[index].cx, hits[index].dur);
        out_add(out, line);
        index += 1;
    }
}
