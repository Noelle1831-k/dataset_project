#include "app.h"

int income_of(const Game *game) {
    int total = 0;
    for (int index = 0; index < game->n; index += 1) {
        if (game->terr[index].owner == 1) {
            total += game->terr[index].value;
        }
    }
    return total;
}

void stats_text(const Game *game, char *out) {
    int owned = owned_count(game);
    int neutral = game->n - owned;
    int garrison = 0;
    for (int index = 0; index < game->n; index += 1) {
        garrison += game->terr[index].garrison;
    }
    int values = income_of(game);
    sprintf(out, "STATS owned=%d neutral=%d garrison=%d gold=%d value=%d income=%d turn=%d",
            owned, neutral, garrison, game->gold, values, values, game->turn);
}

int score_value(const Game *game) {
    int owned = owned_count(game);
    int garrison = owned_sum(game, 0);
    int levels = owned_sum(game, 2);
    return owned * 100 + garrison * 3 + levels * 20 + game->gold / 2;
}

void score_line(const Game *game, char *out) {
    sprintf(out, "SCORE %d", score_value(game));
}
