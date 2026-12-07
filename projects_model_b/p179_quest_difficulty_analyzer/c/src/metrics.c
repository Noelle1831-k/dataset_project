#include "common.h"

static int met_compare_score(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void met_summarize(const Registry *registry, Summary *summary) {
    int64_t scores[QUEST_REGISTRY_MAX];
    size_t index;
    size_t count = registry->count;
    int64_t total = 0;
    memset(summary, 0, sizeof(*summary));
    for (index = 0; index < count; ++index) {
        scores[index] = dom_score(&registry->items[index]);
        total += scores[index];
    }
    qsort(scores, count, sizeof(int64_t), met_compare_score);
    summary->count = (int64_t)count;
    summary->average = count == 0 ? 0 : total / (int64_t)count;
    summary->minimum = count == 0 ? 0 : scores[0];
    summary->maximum = count == 0 ? 0 : scores[count - 1];
    if (count > 0) {
        const int64_t rank = (9 * summary->count + 9) / 10;
        const int64_t safe_rank = rank < 1 ? 1 : rank;
        const int64_t safe_index = safe_rank > summary->count ?
                                   summary->count - 1 : safe_rank - 1;
        summary->p90 = scores[safe_index];
        if (summary->count % 2 == 0) {
            summary->median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
        } else {
            summary->median = scores[count / 2];
        }
    }
    for (index = 0; index < count; ++index) {
        if (scores[index] >= 4500) {
            summary->alerts += 1;
        }
        if (scores[index] > summary->average * 2) {
            summary->outliers += 1;
        }
    }
    reg_tier_counts(registry, summary->tiers);
}

void met_format(const Summary *summary, char *out, size_t capacity) {
    static const char *labels[5] = {
        "EASY", "MODERATE", "HARD", "SEVERE", "LEGENDARY"
    };
    char tiers[256];
    size_t used = 0;
    int slot;
    for (slot = 0; slot < 5; ++slot) {
        const int written = snprintf(tiers + used, sizeof(tiers) - used,
                                     "%s%s:%" PRId64, slot == 0 ? "" : ",",
                                     labels[slot], summary->tiers[slot]);
        if (written > 0) {
            used += (size_t)written;
        }
    }
    snprintf(out, capacity,
             "REPORT total=%" PRId64 " avg=%" PRId64 " min=%" PRId64
             " max=%" PRId64 " median=%" PRId64 " p90=%" PRId64
             " alerts=%" PRId64 " outliers=%" PRId64 " tiers=%s",
             summary->count, summary->average, summary->minimum,
             summary->maximum, summary->median, summary->p90,
             summary->alerts, summary->outliers, tiers);
}
