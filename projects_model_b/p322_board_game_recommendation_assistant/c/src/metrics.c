#include "common.h"

static int met_minutes_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

void met_compute(const Game *games, size_t count, CatalogStats *stats) {
    memset(stats, 0, sizeof(*stats));
    stats->total = count;
    if (count == 0) return;
    int minutes[REG_MAX_GAMES];
    int64_t min_players = 0, max_players = 0, minute_sum = 0, complexity_sum = 0, rating_sum = 0;
    for (size_t index = 0; index < count; ++index) {
        const Game *game = &games[index];
        minutes[index] = game->minutes;
        min_players += game->min_players;
        max_players += game->max_players;
        minute_sum += game->minutes;
        complexity_sum += game->complexity;
        rating_sum += game->rating;
        if (game->complexity > stats->max_complexity) stats->max_complexity = game->complexity;
        for (int current = 0; current < game->theme_count; ++current) {
            bool seen = false;
            for (size_t prior_game = 0; prior_game < index; ++prior_game) {
                for (int prior_theme = 0; prior_theme < games[prior_game].theme_count; ++prior_theme) {
                    if (strcmp(games[prior_game].themes[prior_theme], game->themes[current]) == 0)
                        seen = true;
                }
            }
            if (!seen) ++stats->theme_count;
        }
    }
    qsort(minutes, count, sizeof(int), met_minutes_compare);
    size_t middle = count / 2;
    stats->median_minutes = count % 2 == 0 ? (minutes[middle - 1] + minutes[middle]) / 2
                                           : minutes[middle];
    int64_t divisor = (int64_t)count;
    stats->avg_min_players = (int)(min_players / divisor);
    stats->avg_max_players = (int)(max_players / divisor);
    stats->avg_minutes = (int)(minute_sum / divisor);
    stats->avg_complexity_x100 = (int)((complexity_sum * 100) / divisor);
    stats->avg_rating_x100 = (int)((rating_sum * 100) / divisor);
}

void met_render_themes(const char themes[MAX_THEMES][THEME_LEN], int count, char *out, size_t cap) {
    if (count == 0) {
        snprintf(out, cap, "-");
        return;
    }
    size_t used = 0;
    out[0] = '\0';
    for (int index = 0; index < count; ++index) {
        if (index != 0 && used < cap) {
            out[used++] = ',';
            out[used] = '\0';
        }
        size_t length = strlen(themes[index]);
        if (used + length >= cap) break;
        memcpy(out + used, themes[index], length + 1);
        used += length;
    }
}

void met_render_stats(const CatalogStats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "OK STATS total=%zu theme_count=%zu avg_min_players=%d avg_max_players=%d "
             "avg_minutes=%d median_minutes=%d avg_complexity_x100=%d avg_rating_x100=%d "
             "max_complexity=%d",
             stats->total, stats->theme_count, stats->avg_min_players, stats->avg_max_players,
             stats->avg_minutes, stats->median_minutes, stats->avg_complexity_x100,
             stats->avg_rating_x100, stats->max_complexity);
}

void met_render_pref(const Preferences *pref, char *out, size_t cap) {
    char themes[128];
    met_render_themes((const char (*)[THEME_LEN])pref->themes, pref->theme_count, themes, sizeof(themes));
    snprintf(out, cap, "OK PREF players=%d minutes=%d complexity=%d themes=%s top=%d",
             pref->players, pref->minutes, pref->complexity, themes, pref->top);
}

void met_render_game(int rank, const Game *game, int score, char *out, size_t cap) {
    char themes[128];
    met_render_themes((const char (*)[THEME_LEN])game->themes, game->theme_count, themes, sizeof(themes));
    snprintf(out, cap,
             "GAME rank=%d id=%s name=%s score=%d players=%d-%d minutes=%d complexity=%d "
             "themes=%s rating=%d",
             rank, game->id, game->name, score, game->min_players, game->max_players,
             game->minutes, game->complexity, themes, game->rating);
}
