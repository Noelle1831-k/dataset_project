#include "app.h"

typedef struct {
    int score;
    char id[ID_BUF];
} Candidate;

static int player_points(const Game *game, int players) {
    if (game->minp <= players && players <= game->maxp) {
        return 300;
    }
    return 0;
}

static int duration_points(const Game *game, int wanted) {
    int gap = abs_int(game->dur - wanted);
    if (gap <= 15) {
        return 200;
    }
    if (gap <= 45) {
        return 130;
    }
    if (gap <= 90) {
        return 60;
    }
    return 0;
}

static int complexity_points(const Game *game, int wanted) {
    int gap = abs_int(game->cx - wanted);
    if (gap == 0) {
        return 150;
    }
    if (gap == 1) {
        return 90;
    }
    if (gap == 2) {
        return 30;
    }
    return 0;
}

static int theme_points(const Game *game, const char *wanted) {
    if (strcmp(wanted, "any") == 0) {
        return 50;
    }
    if (strcmp(game->theme, wanted) == 0) {
        return 100;
    }
    return 0;
}

int score_game(const Game *game, const Store *store) {
    int total = 0;
    total += player_points(game, store->pref_players);
    total += duration_points(game, store->pref_dur);
    total += complexity_points(game, store->pref_cx);
    total += theme_points(game, store->pref_theme);
    total += game->rating * 2;
    return total;
}

int eligible(const Game *game, const Store *store) {
    if (!(game->minp <= store->pref_players && store->pref_players <= game->maxp)) {
        return 0;
    }
    if (abs_int(game->dur - store->pref_dur) > DURATION_WINDOW) {
        return 0;
    }
    if (abs_int(game->cx - store->pref_cx) > COMPLEXITY_WINDOW) {
        return 0;
    }
    return 1;
}

static int compare_candidates(const void *left, const void *right) {
    const Candidate *a = (const Candidate *)left;
    const Candidate *b = (const Candidate *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    return strcmp(a->id, b->id);
}

void cmd_rec(Store *store, char **toks, int ntok, Out *out) {
    static Candidate candidates[MAX_GAMES];
    int count = 0;
    int index = 0;
    int limit = 0;
    char line[OUT_LINE_LEN];
    if (ntok != 2) {
        out_add(out, "ERR BAD_ARGS");
        return;
    }
    if (!parse_int_strict(toks[1], &limit)) {
        out_add(out, "ERR BAD_ARGS");
        return;
    }
    if (limit < MIN_LIMIT || limit > MAX_LIMIT) {
        out_add(out, "ERR BAD_LIMIT");
        return;
    }
    while (index < store->count) {
        if (eligible(&store->games[index], store)) {
            candidates[count].score = score_game(&store->games[index], store);
            snprintf(candidates[count].id, ID_BUF, "%s", store->games[index].id);
            count += 1;
        }
        index += 1;
    }
    qsort(candidates, (size_t)count, sizeof(Candidate), compare_candidates);
    if (count > limit) {
        count = limit;
    }
    snprintf(line, sizeof line, "REC %d", count);
    out_add(out, line);
    index = 0;
    while (index < count) {
        snprintf(line, sizeof line, "%s %d", candidates[index].id, candidates[index].score);
        out_add(out, line);
        index += 1;
    }
}
