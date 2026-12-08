#include "common.h"

static int score_cmp(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_calculate(const Hero *heroes, size_t n, Stats *stats) {
    int64_t scores[MAX_HEROES];
    for (size_t i = 0; i < n; i += 1) {
        scores[i] = heroes[i].score;
    }
    qsort(scores, n, sizeof(int64_t), score_cmp);
    memset(stats, 0, sizeof(*stats));
    stats->n = (int64_t)n;
    for (size_t i = 0; i < n; i += 1) {
        stats->sum += scores[i];
    }
    stats->mean = stats->sum / stats->n;
    int64_t middle = stats->n / 2;
    if (stats->n % 2 != 0) {
        stats->median = scores[middle];
    } else {
        stats->median = (scores[middle - 1] + scores[middle]) / 2;
    }
    stats->p90 = scores[(stats->n - 1) * 9 / 10];
    int64_t deviations = 0;
    for (size_t i = 0; i < n; i += 1) {
        deviations += scores[i] > stats->mean
            ? scores[i] - stats->mean : stats->mean - scores[i];
    }
    stats->mad = deviations / stats->n;
    for (size_t i = 0; i < n; i += 1) {
        if (scores[i] > stats->mean + 2 * stats->mad) {
            stats->outliers += 1;
        }
    }
    stats->min = scores[0];
    stats->max = scores[n - 1];
}

void met_hero(const Hero *hero, char *out, size_t cap) {
    snprintf(out, cap, "HERO id=%s class=%s status=%s hp=%" PRId64 " score=%" PRId64,
             hero->id, hero->cls, dom_status_name(hero->status), hero->hp, hero->score);
}

void met_rank(int64_t index, const Hero *hero, char *out, size_t cap) {
    snprintf(out, cap,
             "RANK %" PRId64 " id=%s class=%s score=%" PRId64 " gold=%" PRId64
             " hp=%" PRId64,
             index, hero->id, hero->cls, hero->score, hero->gold, hero->hp);
}

void met_report(const Hero *hero, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT id=%s class=%s status=%s hp=%" PRId64 " max_hp=%" PRId64
             " atk=%" PRId64 " def=%" PRId64 " gold=%" PRId64 " floor=%" PRId64
             " turns=%" PRId64 " kills=%" PRId64 " score=%" PRId64,
             hero->id, hero->cls, dom_status_name(hero->status), hero->hp,
             hero->max_hp, hero->atk, hero->def, hero->gold, hero->floor,
             hero->turns, hero->kills, hero->score);
}

void met_stats(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "STATS n=%" PRId64 " sum=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " mad=%" PRId64
             " outliers=%" PRId64 " min=%" PRId64 " max=%" PRId64,
             stats->n, stats->sum, stats->mean, stats->median, stats->p90,
             stats->mad, stats->outliers, stats->min, stats->max);
}
