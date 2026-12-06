#include "app.h"

void print_err(const char *code) {
    printf("ERR %s\n", code);
}

void cmd_create(GameStore *store, int argc, char **argv) {
    char theme[MAX_THEME];
    int rows = 0;
    int cols = 0;
    int rows_ok = 0;
    int cols_ok = 0;
    Game *slot = NULL;
    if (!arity_ok(argc, 4, 4)) {
        print_err("ARG_COUNT");
        return;
    }
    copy_lower(theme, sizeof(theme), argv[1]);
    rows_ok = parse_int(argv[2], &rows);
    cols_ok = parse_int(argv[3], &cols);
    if (!valid_id(argv[0])) {
        print_err("SYNTAX");
        return;
    }
    if (!theme_exists(theme)) {
        print_err("THEME");
        return;
    }
    if (!rows_ok || !cols_ok || !valid_dims(rows, cols)) {
        print_err("DIM");
        return;
    }
    if (find_index(store, argv[0]) >= 0) {
        print_err("EXISTS");
        return;
    }
    if (store->count >= MAX_GAMES) {
        print_err("LIMIT");
        return;
    }
    slot = &store->games[store->count];
    init_game(slot, argv[0], theme, rows, cols);
    store->count += 1;
    printf("OK CREATED %s %d\n", slot->id, slot->count);
}

void cmd_flip(GameStore *store, int argc, char **argv) {
    Game *game = NULL;
    int card = 0;
    int first = 0;
    if (!arity_ok(argc, 2, 2)) {
        print_err("ARG_COUNT");
        return;
    }
    game = find_game(store, argv[0]);
    if (game == NULL) {
        print_err("NO_GAME");
        return;
    }
    if (strcmp(game->status, "won") == 0) {
        print_err("STATUS");
        return;
    }
    card = parse_index(argv[1], game->count);
    if (card < 0) {
        print_err("INDEX");
        return;
    }
    if (game->state[card] != 0) {
        print_err("CARD_STATE");
        return;
    }
    push_history(game);
    game->state[card] = 1;
    if (game->pending < 0) {
        game->pending = card;
        printf("OK REVEAL %s %d %s\n", game->id, card, game->cards[card]);
        return;
    }
    first = game->pending;
    game->pending = -1;
    game->moves += 1;
    if (strcmp(game->cards[first], game->cards[card]) == 0) {
        game->state[first] = 2;
        game->state[card] = 2;
        game->matches += 1;
        game->streak += 1;
        if (game->streak > game->best) {
            game->best = game->streak;
        }
        game->score += 100 + 25 * game->streak;
        printf("OK MATCH %s %d %s %lld\n", game->id, card, game->cards[card], game->score);
        if (game->matches == game->count / 2) {
            snprintf(game->status, sizeof(game->status), "%s", "won");
            printf("OK WIN %s %lld %d\n", game->id, game->score, game->moves);
        }
        return;
    }
    game->state[first] = 0;
    game->state[card] = 0;
    game->streak = 0;
    game->score -= 10;
    if (game->score < 0) {
        game->score = 0;
    }
    printf("OK MISS %s %d %s %lld\n", game->id, card, game->cards[card], game->score);
}

void cmd_undo(GameStore *store, int argc, char **argv) {
    Game *game = NULL;
    if (!arity_ok(argc, 1, 1)) {
        print_err("ARG_COUNT");
        return;
    }
    game = find_game(store, argv[0]);
    if (game == NULL) {
        print_err("NO_GAME");
        return;
    }
    if (!restore_history(game)) {
        print_err("NO_HISTORY");
        return;
    }
    printf("OK UNDO %s %lld\n", game->id, game->score);
}

void cmd_remove(GameStore *store, int argc, char **argv) {
    int index = 0;
    if (!arity_ok(argc, 1, 1)) {
        print_err("ARG_COUNT");
        return;
    }
    index = find_index(store, argv[0]);
    if (index < 0) {
        print_err("NO_GAME");
        return;
    }
    remove_game(store, index);
    printf("OK REMOVED %s\n", argv[0]);
}
