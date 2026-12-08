#include "common.h"

static int met_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static int64_t *met_sorted_copy(const int64_t *values, size_t count) {
    if (count == 0) {
        return NULL;
    }
    int64_t *copy = (int64_t *)malloc(count * sizeof(int64_t));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), met_compare);
    return copy;
}

int64_t met_mean(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (size_t index = 0; index < count; index += 1) {
        total += values[index];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, size_t count) {
    int64_t *ordered = met_sorted_copy(values, count);
    if (ordered == NULL) {
        return 0;
    }
    size_t mid = count / 2;
    int64_t result = ordered[mid];
    if (count % 2 == 0) {
        result = (ordered[mid - 1] + ordered[mid]) / 2;
    }
    free(ordered);
    return result;
}

int64_t met_percentile(const int64_t *values, size_t count, int pct) {
    int64_t *ordered = met_sorted_copy(values, count);
    if (ordered == NULL) {
        return 0;
    }
    size_t rank = (count - 1) * (size_t)pct / 100;
    int64_t result = ordered[rank];
    free(ordered);
    return result;
}

int64_t met_outliers(const int64_t *values, size_t count) {
    if (count < 3) {
        return 0;
    }
    int64_t mean = met_mean(values, count);
    int64_t spread = 0;
    for (size_t index = 0; index < count; index += 1) {
        int64_t gap = values[index] > mean ? values[index] - mean : mean - values[index];
        spread += gap;
    }
    int64_t mad = spread / (int64_t)count;
    if (mad == 0) {
        return 0;
    }
    int64_t flagged = 0;
    for (size_t index = 0; index < count; index += 1) {
        int64_t gap = values[index] > mean ? values[index] - mean : mean - values[index];
        if (gap >= mad * 2) {
            flagged += 1;
        }
    }
    return flagged;
}

void met_print_kingdom(const Kingdom *kingdom) {
    printf("KINGDOM %s %s status=%s gold=%" PRId64 " grain=%" PRId64 " troops=%" PRId64
           " score=%" PRId64 " territories=%d\n", kingdom->kid, kingdom->house,
           kingdom->active ? "active" : "fallen", kingdom->gold, kingdom->grain, kingdom->troops,
           dom_score(kingdom), dom_holdings(kingdom));
}

void met_print_assets(const Kingdom *kingdom) {
    printf("ASSETS farm=%" PRId64 " barracks=%" PRId64 " market=%" PRId64 " wall=%" PRId64
           "\n", kingdom->assets[0], kingdom->assets[1], kingdom->assets[2], kingdom->assets[3]);
}

void met_print_state(const Registry *registry, const Journal *journal) {
    int64_t gold = 0;
    int64_t grain = 0;
    int64_t troops = 0;
    reg_totals(registry, &gold, &grain, &troops);
    printf("STATE kingdoms=%zu turn=%" PRId64 " journal=%zu gold=%" PRId64 " troops=%" PRId64
           "\n", reg_size(registry), registry->turn, jrn_size(journal), gold, troops);
}

void met_print_score(const int64_t *scores, size_t count) {
    int64_t high = 0;
    int64_t low = 0;
    if (count > 0) {
        high = scores[0];
        low = scores[0];
        for (size_t index = 1; index < count; index += 1) {
            if (scores[index] > high) {
                high = scores[index];
            }
            if (scores[index] < low) {
                low = scores[index];
            }
        }
    }
    printf("SCORE mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64
           " min=%" PRId64 " outliers=%" PRId64 "\n", met_mean(scores, count),
           met_median(scores, count), met_percentile(scores, count, 90), high, low,
           met_outliers(scores, count));
}

void met_print_report(const Registry *registry, const Journal *journal, const int64_t *scores,
                      size_t count) {
    met_print_state(registry, journal);
    met_print_score(scores, count);
    printf("END REPORT kingdoms=%zu\n", reg_size(registry));
}
