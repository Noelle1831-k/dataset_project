#include "app.h"

int analytics_average_hp(const Game *game) {
    const Fighter *rows[MAX_FIGHTERS];
    int alive = query_living(game, rows, MAX_FIGHTERS);
    if (alive == 0) {
        return 0;
    }
    return query_total_hp(game) / alive;
}

int analytics_top_score(const Game *game) {
    const Fighter *rows[MAX_FIGHTERS];
    int alive = query_living(game, rows, MAX_FIGHTERS);
    int best = 0;
    bool first = true;
    int index = 0;
    for (index = 0; index < alive; index += 1) {
        int score = rows[index]->score;
        if (first || score > best) {
            best = score;
            first = false;
        }
    }
    return best;
}

void analytics_stats(const Game *game, char *out, int cap) {
    const Fighter *rows[MAX_FIGHTERS];
    int alive = query_living(game, rows, MAX_FIGHTERS);
    int cowboys = 0;
    int outlaws = 0;
    int civilians = 0;
    query_role_counts(game, &cowboys, &outlaws, &civilians);
    snprintf(out, (size_t)cap, "STATS %d %d %d %d %d %d %d %d %d %d %d",
             alive, cowboys, outlaws, civilians, game->shots, game->hits,
             game->misses, game->kills, game->civilian_hits,
             analytics_average_hp(game), analytics_top_score(game));
}
