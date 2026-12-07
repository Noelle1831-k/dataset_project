#include "common.h"

static int cmp_int64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

int64_t met_median(const int64_t *values, int n) {
    if (n <= 0) return 0;
    int64_t sorted[MAX_CLIPS];
    memcpy(sorted, values, (size_t)n * sizeof(int64_t));
    qsort(sorted, (size_t)n, sizeof(int64_t), cmp_int64);
    if (n % 2 == 1) return sorted[n / 2];
    return (sorted[n / 2 - 1] + sorted[n / 2]) / 2;
}

int64_t met_p90(const int64_t *values, int n) {
    if (n <= 0) return 0;
    int64_t sorted[MAX_CLIPS];
    memcpy(sorted, values, (size_t)n * sizeof(int64_t));
    qsort(sorted, (size_t)n, sizeof(int64_t), cmp_int64);
    return sorted[(9 * n) / 10];
}

const char *met_modal(const Registry *reg) {
    static const char *const actions[] = {"TRIM", "COLOR_BOOST", "STABILIZE",
                                          "REFRAME", "KEEP", "BALANCE"};
    if (reg->n == 0) return "NONE";
    const char *best = "NONE";
    int best_count = -1;
    for (int k = 0; k < 6; ++k) {
        int count = 0;
        for (int i = 0; i < reg->n; ++i) {
            if (strcmp(reg->items[i].action, actions[k]) == 0) ++count;
        }
        if (count > best_count
            || (count == best_count && strcmp(actions[k], best) < 0)) {
            best = actions[k];
            best_count = count;
        }
    }
    return best;
}

int met_report(const Registry *reg, char (*lines)[LINE_CAP], int cap) {
    if (cap < 1) return 0;
    if (reg->n == 0) {
        snprintf(lines[0], LINE_CAP, "COUNT 0");
        if (cap > 1) {
            snprintf(lines[1], LINE_CAP,
                     "SUMMARY count=0 total_dur=0 mean_score=0 median_score=0 "
                     "p90_score=0 top_action=NONE");
        }
        return cap > 1 ? 2 : 1;
    }
    int64_t total_dur = 0;
    int64_t total_score = 0;
    int64_t scores[MAX_CLIPS];
    for (int i = 0; i < reg->n; ++i) {
        total_dur += reg->items[i].dur;
        total_score += reg->items[i].score;
        scores[i] = reg->items[i].score;
    }
    snprintf(lines[0], LINE_CAP, "COUNT %d", reg->n);
    if (cap > 1) {
        snprintf(lines[1], LINE_CAP,
                 "SUMMARY count=%d total_dur=%" PRId64 " mean_score=%" PRId64
                 " median_score=%" PRId64 " p90_score=%" PRId64 " top_action=%s",
                 reg->n, total_dur, total_score / reg->n,
                 met_median(scores, reg->n), met_p90(scores, reg->n), met_modal(reg));
    }
    return cap > 1 ? 2 : 1;
}
