#include "app.h"

static int cmp_scores(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long mean_score(long long total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / (long long)count;
}

long long median_score(const Player *players, int count) {
    long long values[MAX_PLAYERS];
    Player scored[MAX_PLAYERS];
    int kept = 0;
    int i = 0;
    int mid = 0;
    if (count <= 0) {
        return 0;
    }
    kept = filter_by_score(players, count, 0, scored, MAX_PLAYERS);
    while (i < kept) {
        values[i] = scored[i].score;
        i += 1;
    }
    if (kept > 1) {
        qsort(values, (size_t)kept, sizeof(long long), cmp_scores);
    }
    mid = kept / 2;
    if (kept % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void score_extremes(const Player *players, int count, long long *high, long long *low) {
    Player ordered[MAX_PLAYERS];
    *high = 0;
    *low = 0;
    if (count <= 0) {
        return;
    }
    rank_players(players, count, ordered);
    *high = ordered[0].score;
    *low = ordered[count - 1].score;
}

void cmd_stats(const Game *game, char *out) {
    long long total = total_score(game);
    long long high = 0;
    long long low = 0;
    long long mean = 0;
    long long median = 0;
    int count = game->player_count;
    score_extremes(game->players, count, &high, &low);
    mean = mean_score(total, count);
    median = median_score(game->players, count);
    snprintf(out, OUT_CAP, "OK STATS %d %d %lld %lld %lld %lld %lld",
             count, game->roll_count, total, high, low, mean, median);
}
