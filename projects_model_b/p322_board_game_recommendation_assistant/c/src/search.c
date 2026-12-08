#include "common.h"

bool srch_eligible(const Game *game, const Preferences *pref) {
    return game->min_players <= pref->players && pref->players <= game->max_players &&
           game->minutes <= pref->minutes;
}

int srch_theme_affinity(const Game *game, const Preferences *pref) {
    if (pref->theme_count == 0) return 1000;
    int hits = 0;
    for (int wanted = 0; wanted < pref->theme_count; ++wanted) {
        for (int offered = 0; offered < game->theme_count; ++offered) {
            if (strcmp(pref->themes[wanted], game->themes[offered]) == 0) ++hits;
        }
    }
    int bonus = 500 * hits;
    return bonus > 1500 ? 1500 : bonus;
}

int srch_score(const Game *game, const Preferences *pref) {
    int shorter = pref->minutes < game->minutes ? pref->minutes : game->minutes;
    int longer = pref->minutes > game->minutes ? pref->minutes : game->minutes;
    int duration_fit = (int)((2500LL * shorter) / longer);
    int difference = game->complexity - pref->complexity;
    if (difference < 0) difference = -difference;
    int complexity_fit = 2000 - 300 * difference;
    int total = 2000 + duration_fit + complexity_fit + srch_theme_affinity(game, pref) +
                20 * game->rating;
    return total > 10000 ? 10000 : total;
}

static int srch_compare(const void *left_raw, const void *right_raw) {
    const ScoredGame *left = (const ScoredGame *)left_raw;
    const ScoredGame *right = (const ScoredGame *)right_raw;
    if (left->score != right->score) return left->score > right->score ? -1 : 1;
    if (left->game.rating != right->game.rating) return left->game.rating > right->game.rating ? -1 : 1;
    int by_name = strcmp(left->game.name, right->game.name);
    if (by_name != 0) return by_name;
    return strcmp(left->game.id, right->game.id);
}

size_t srch_rank(const Game *games, size_t count, const Preferences *pref, int top,
                 ScoredGame *out) {
    size_t matched = 0;
    for (size_t index = 0; index < count; ++index) {
        if (!srch_eligible(&games[index], pref)) continue;
        out[matched].game = games[index];
        out[matched].score = srch_score(&games[index], pref);
        ++matched;
    }
    qsort(out, matched, sizeof(ScoredGame), srch_compare);
    size_t keep = (size_t)top;
    if (keep > matched) keep = matched;
    return keep;
}
