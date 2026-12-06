#include "app.h"

static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return a - b;
}

int accuracy_bp(int matches, int moves) {
    if (moves <= 0) {
        return 0;
    }
    return (matches * 10000) / moves;
}

int pairs_left(const Game *game) {
    return game->count / 2 - game->matches;
}

void print_stats(const Game *game) {
    printf("STATS %s %s %d %d %d %lld %d %d %d\n", game->id, game->status, game->moves, game->matches,
           pairs_left(game), game->score, accuracy_bp(game->matches, game->moves), game->streak,
           game->best);
}

static int median_score(const int *values, int count) {
    int sorted[MAX_GAMES];
    int index = 0;
    if (count == 0) {
        return 0;
    }
    while (index < count) {
        sorted[index] = values[index];
        index += 1;
    }
    qsort(sorted, (size_t)count, sizeof(sorted[0]), cmp_int);
    index = count / 2;
    if (count % 2 == 1) {
        return sorted[index];
    }
    return (sorted[index - 1] + sorted[index]) / 2;
}

void cmd_stats(GameStore *store, int argc, char **argv) {
    char key[MAX_THEME];
    Game *game = NULL;
    int scores[MAX_GAMES];
    int playing = 0;
    int won = 0;
    int best = 0;
    int index = 0;
    long long total = 0;
    if (!arity_ok(argc, 1, 1)) {
        print_err("ARG_COUNT");
        return;
    }
    copy_lower(key, sizeof(key), argv[0]);
    if (strcmp(key, "all") == 0) {
        while (index < store->count) {
            const Game *item = &store->games[index];
            if (strcmp(item->status, "won") == 0) {
                won += 1;
            } else {
                playing += 1;
            }
            total += item->score;
            if (item->best > best) {
                best = item->best;
            }
            scores[index] = (int)item->score;
            index += 1;
        }
        printf("STATS ALL %d %d %d %lld %d %d\n", store->count, playing, won, total,
               median_score(scores, store->count), best);
        return;
    }
    game = find_game(store, argv[0]);
    if (game == NULL) {
        print_err("NO_GAME");
        return;
    }
    print_stats(game);
}
