#include "app.h"

static int keep_game(const Game *game, const char *theme, const char *status) {
    if (strcmp(theme, "all") != 0 && strcmp(game->theme, theme) != 0) {
        return 0;
    }
    if (strcmp(status, "all") == 0) {
        return 1;
    }
    return strcmp(game->status, status) == 0;
}

static int cmp_list(const void *left, const void *right) {
    const Game *a = *(const Game *const *)left;
    const Game *b = *(const Game *const *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->matches != b->matches) {
        return a->matches > b->matches ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void cmd_list(GameStore *store, int argc, char **argv) {
    char theme[MAX_THEME];
    char status[8];
    const Game *selected[MAX_GAMES];
    int total = 0;
    int index = 0;
    if (!arity_ok(argc, 0, 2)) {
        print_err("ARG_COUNT");
        return;
    }
    copy_lower(theme, sizeof(theme), argc >= 1 ? argv[0] : "all");
    copy_lower(status, sizeof(status), argc == 2 ? argv[1] : "all");
    if (strcmp(theme, "all") != 0 && !theme_exists(theme)) {
        print_err("THEME");
        return;
    }
    if (strcmp(status, "playing") != 0 && strcmp(status, "won") != 0 && strcmp(status, "all") != 0) {
        print_err("STATUS");
        return;
    }
    while (index < store->count) {
        const Game *game = &store->games[index];
        if (keep_game(game, theme, status)) {
            selected[total] = game;
            total += 1;
        }
        index += 1;
    }
    qsort(selected, (size_t)total, sizeof(selected[0]), cmp_list);
    printf("LIST %d\n", total);
    index = 0;
    while (index < total) {
        const Game *game = selected[index];
        printf("G %s %s %lld %d %s\n", game->id, game->theme, game->score, game->matches, game->status);
        index += 1;
    }
}
