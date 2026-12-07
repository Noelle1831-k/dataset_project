#include "common.h"

static int compare_scores(const void *lhs, const void *rhs) {
    int64_t left = *(const int64_t *)lhs;
    int64_t right = *(const int64_t *)rhs;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void met_summarize(const Hero *heroes, int n, Stats *stats) {
    int64_t scores[MAX_HEROES];
    int64_t total = 0;
    memset(stats, 0, sizeof(*stats));
    stats->count = (int64_t)n;
    if (n == 0) {
        return;
    }
    for (int i = 0; i < n; i++) {
        scores[i] = heroes[i].score;
        total += heroes[i].score;
        if (heroes[i].score > stats->max_score) {
            stats->max_score = heroes[i].score;
        }
    }
    qsort(scores, (size_t)n, sizeof(int64_t), compare_scores);
    stats->avg = total / stats->count;
    stats->median = scores[(size_t)((n - 1) / 2)];
}

void met_summary_line(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap, "FILTER count=%lld avg_score=%lld median_score=%lld max_score=%lld",
             (long long)stats->count, (long long)stats->avg, (long long)stats->median,
             (long long)stats->max_score);
}

void met_hero_line(const Hero *hero, char *out, size_t cap) {
    snprintf(out, cap,
             "HERO id=%s cell=%lld hp=%lld power=%lld armor=%lld kills=%lld score=%lld status=%s",
             hero->id, (long long)hero->cell, (long long)hero->hp, (long long)hero->power,
             (long long)hero->armor, (long long)hero->kills, (long long)hero->score,
             dom_status_name(hero->fallen));
}

void met_rank_line(size_t index, const Hero *hero, char *out, size_t cap) {
    snprintf(out, cap, "RANK n=%lld id=%s score=%lld kills=%lld", (long long)index, hero->id,
             (long long)hero->score, (long long)hero->kills);
}
