#include "common.h"

int64_t met_accuracy(const DomStats *stats) {
    if (stats->passes == 0) {
        return 0;
    }
    return stats->completed * 10000 / stats->passes;
}

void met_cards(const DomStats *stats, char *out, size_t cap) {
    snprintf(out, cap, "%" PRId64 ",%" PRId64, stats->yellow, stats->red);
}

void met_state(const DomMatch *match, char *out, size_t cap) {
    char home_cards[32];
    char away_cards[32];
    met_cards(&match->stats[0], home_cards, sizeof(home_cards));
    met_cards(&match->stats[1], away_cards, sizeof(away_cards));
    snprintf(out, cap,
             "STATE %s home=%s away=%s venue=%s weather=%s t=%" PRId64
             " score=%" PRId64 "-%" PRId64
             " shots=%" PRId64 "-%" PRId64
             " goals=%" PRId64 "-%" PRId64
             " cards=%s-%s",
             match->mid, match->home, match->away, match->venue,
             match->weather, match->tick,
             match->score[0], match->score[1],
             match->stats[0].shots, match->stats[1].shots,
             match->stats[0].goals, match->stats[1].goals,
             home_cards, away_cards);
}

void met_score(const DomMatch *match, char *out, size_t cap) {
    char home_cards[32];
    char away_cards[32];
    met_cards(&match->stats[0], home_cards, sizeof(home_cards));
    met_cards(&match->stats[1], away_cards, sizeof(away_cards));
    snprintf(out, cap,
             "SCORE %s score=%" PRId64 "-%" PRId64
             " shots=%" PRId64 "-%" PRId64
             " ontarget=%" PRId64 "-%" PRId64
             " pass=%" PRId64 "/%" PRId64 "-%" PRId64 "/%" PRId64
             " acc=%" PRId64 "-%" PRId64
             " fouls=%" PRId64 "-%" PRId64
             " cards=%s-%s",
             match->mid, match->score[0], match->score[1],
             match->stats[0].shots, match->stats[1].shots,
             match->stats[0].ontarget, match->stats[1].ontarget,
             match->stats[0].completed, match->stats[0].passes,
             match->stats[1].completed, match->stats[1].passes,
             met_accuracy(&match->stats[0]), met_accuracy(&match->stats[1]),
             match->stats[0].fouls, match->stats[1].fouls,
             home_cards, away_cards);
}

int64_t met_mean_goals(DomMatch **items, int count) {
    int64_t total = 0;
    int index;
    if (count == 0) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        total += items[index]->score[0] + items[index]->score[1];
    }
    return total / (2 * (int64_t)count);
}

static int i64_cmp(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

int64_t met_median_shots(DomMatch **items, int count) {
    int64_t *values;
    int64_t result;
    int index;
    if (count == 0) {
        return 0;
    }
    values = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (values == NULL) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        values[index] = items[index]->stats[0].shots +
                        items[index]->stats[1].shots;
    }
    qsort(values, (size_t)count, sizeof(int64_t), i64_cmp);
    result = values[count / 2];
    free(values);
    return result;
}
