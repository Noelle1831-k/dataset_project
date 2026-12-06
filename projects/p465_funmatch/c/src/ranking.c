#include "app.h"

static int cmp_rank(const void *left, const void *right) {
    const Game *a = *(const Game *const *)left;
    const Game *b = *(const Game *const *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->matches != b->matches) {
        return a->matches > b->matches ? -1 : 1;
    }
    if (a->moves != b->moves) {
        return a->moves < b->moves ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void cmd_rank(GameStore *store, int argc, char **argv) {
    char theme[MAX_THEME];
    int width = 0;
    int take = 0;
    int found = 0;
    int index = 0;
    const Game *pool[MAX_GAMES];
    if (!arity_ok(argc, 2, 2)) {
        print_err("ARG_COUNT");
        return;
    }
    copy_lower(theme, sizeof(theme), argv[0]);
    if (!theme_exists(theme)) {
        print_err("THEME");
        return;
    }
    if (!parse_int(argv[1], &width) || width < 1 || width > RANK_LIMIT) {
        print_err("RANGE");
        return;
    }
    while (index < store->count) {
        const Game *game = &store->games[index];
        if (strcmp(game->theme, theme) == 0) {
            pool[found] = game;
            found += 1;
        }
        index += 1;
    }
    qsort(pool, (size_t)found, sizeof(pool[0]), cmp_rank);
    take = width < found ? width : found;
    printf("RANK %d\n", take);
    index = 0;
    while (index < take) {
        const Game *game = pool[index];
        printf("R %d %s %lld %d\n", index + 1, game->id, game->score, game->matches);
        index += 1;
    }
}
